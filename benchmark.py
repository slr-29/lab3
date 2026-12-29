import csv
import os
import random
import re
import statistics
import subprocess
import matplotlib.pyplot as plt

EXE_PATH = os.path.abspath("lab3.exe")
TEMP_FILE = "temp_input.txt"
CSV_FILE = "times.csv"
PLOT_FILE = "comparison.png"

SIZES = [500, 1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000]
REPEATS = 5
SEED = 42

INS_RE = re.compile(r"Время сортировки прямым включением:\s*([\d.]+)")
MRG_RE = re.compile(r"Время сортировки слиянием:\s*([\d.]+)")


def measure(size: int, rng: random.Random) -> tuple[float, float]:
    data = [rng.randint(-100000, 100000) for _ in range(size)]
    # Для проверки лучшего/худшего случая одну из строк:
    # data.sort()
    # data.sort(reverse=True)

    with open(TEMP_FILE, "w", encoding="utf-8") as f:
        f.write(" ".join(map(str, data)) + "\n")

    ins_runs = []
    mrg_runs = []

    for _ in range(REPEATS):
        proc = subprocess.run(
            [EXE_PATH, "--file", TEMP_FILE],
            capture_output=True,
            text=True,
            encoding="utf-8",
            errors="replace",
        )
        if proc.returncode != 0:
            raise RuntimeError(f"lab3.exe завершился с ошибкой:\n{proc.stderr or proc.stdout}")

        m_ins = INS_RE.search(proc.stdout)
        m_mrg = MRG_RE.search(proc.stdout)
        if not m_ins or not m_mrg:
            raise ValueError(f"Не удалось распарсить время из вывода:\n{proc.stdout}")

        ins_runs.append(float(m_ins.group(1)))
        mrg_runs.append(float(m_mrg.group(1)))

    return statistics.median(ins_runs) * 1000.0, statistics.median(mrg_runs) * 1000.0


def find_crossover(sizes, ins_ms, mrg_ms):
    for i in range(1, len(sizes)):
        d_prev = ins_ms[i - 1] - mrg_ms[i - 1]
        d_curr = ins_ms[i] - mrg_ms[i]
        if d_prev <= 0 and d_curr >= 0 and d_curr != d_prev:
            frac = -d_prev / (d_curr - d_prev)
            n_cross = sizes[i - 1] + frac * (sizes[i] - sizes[i - 1])
            t_cross = mrg_ms[i - 1] + frac * (mrg_ms[i] - mrg_ms[i - 1])
            return n_cross, t_cross
    return None


def main():
    if not os.path.exists(EXE_PATH):
        raise FileNotFoundError(f"Не найден {EXE_PATH}. Сначала собери проект через make.")

    rng = random.Random(SEED)
    ins_ms = []
    mrg_ms = []

    try:
        for n in SIZES:
            t_ins, t_mrg = measure(n, rng)
            ins_ms.append(t_ins)
            mrg_ms.append(t_mrg)
            print(f"n={n:5d} | insertion: {t_ins:8.3f} мс | merge: {t_mrg:8.3f} мс")
    finally:
        if os.path.exists(TEMP_FILE):
            os.remove(TEMP_FILE)

    with open(CSV_FILE, "w", newline="", encoding="utf-8-sig") as f:
        writer = csv.writer(f, delimiter=";")
        writer.writerow(["n", "insertion_ms", "merge_ms"])
        for n, t_ins, t_mrg in zip(SIZES, ins_ms, mrg_ms):
            writer.writerow([n, f"{t_ins:.3f}", f"{t_mrg:.3f}"])

    plt.figure(figsize=(9, 5.5))
    plt.plot(SIZES, ins_ms, marker="o", linewidth=2, label="Сортировка прямым включением")
    plt.plot(SIZES, mrg_ms, marker="s", linewidth=2, label="Сортировка слиянием")

    cross = find_crossover(SIZES, ins_ms, mrg_ms)
    if cross is not None:
        n_cross, t_cross = cross
        plt.scatter([n_cross], [t_cross], color="red", zorder=5, s=60,
                    label=f"Точка пересечения (n ≈ {n_cross:.0f})")
        plt.annotate(
            f"n ≈ {n_cross:.0f}",
            xy=(n_cross, t_cross),
            xytext=(8, 12),
            textcoords="offset points",
        )

    plt.title("Сравнение времени сортировок на стеке")
    plt.xlabel("Количество элементов, n")
    plt.ylabel("Время (медиана), мс")
    plt.grid(True, linestyle="--", alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(PLOT_FILE, dpi=200)
    print(f"\nСохранено: {CSV_FILE} и {PLOT_FILE}")
    plt.show()


if __name__ == "__main__":
    main()