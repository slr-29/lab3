import csv
import os
import random
import re
import statistics
import subprocess
import matplotlib.pyplot as plt

SCRIPT_DIR = os.path.dirname(os.path.abspath(__file__))
EXE_PATH = os.path.join(SCRIPT_DIR, "lab3.exe")
TEMP_FILE = os.path.join(SCRIPT_DIR, "temp_small.txt")
CSV_FILE = os.path.join(SCRIPT_DIR, "times_small.csv")
PLOT_FILE = os.path.join(SCRIPT_DIR, "comparison_small.png")

SIZES = [5, 10, 15, 20, 25, 30, 40, 50, 65, 100]
TRIALS = 25
SEED = 42

INS_RE = re.compile(r"Время\s+(?:сортировки прямым включением|insertion_sort):\s*([\d.]+)")
MRG_RE = re.compile(r"Время\s+(?:сортировки слиянием|merge_sort):\s*([\d.]+)")


def run_once(data: list[int]) -> tuple[float, float]:
    with open(TEMP_FILE, "w", encoding="utf-8") as f:
        f.write(" ".join(map(str, data)) + "\n")

    proc = subprocess.run(
        [EXE_PATH, "--file", TEMP_FILE],
        cwd=SCRIPT_DIR,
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

    return float(m_ins.group(1)) * 1_000_000.0, float(m_mrg.group(1)) * 1_000_000.0


def main():
    if not os.path.exists(EXE_PATH):
        raise FileNotFoundError(f"Не найден {EXE_PATH}. Сначала собери проект через make.")

    rng = random.Random(SEED)
    ins_us = []
    mrg_us = []

    try:
        for _ in range(3):
            run_once([rng.randint(-1000, 1000) for _ in range(50)])

        for n in SIZES:
            ins_runs = []
            mrg_runs = []
            for _ in range(TRIALS):
                data = [rng.randint(-100000, 100000) for _ in range(n)]
                t_ins, t_mrg = run_once(data)
                ins_runs.append(t_ins)
                mrg_runs.append(t_mrg)

            med_ins = statistics.median(ins_runs)
            med_mrg = statistics.median(mrg_runs)
            ins_us.append(med_ins)
            mrg_us.append(med_mrg)
            print(f"n={n:3d} | insertion: {med_ins:7.2f} мкс | merge: {med_mrg:7.2f} мкс")
    finally:
        if os.path.exists(TEMP_FILE):
            os.remove(TEMP_FILE)

    with open(CSV_FILE, "w", newline="", encoding="utf-8-sig") as f:
        writer = csv.writer(f, delimiter=";")
        writer.writerow(["n", "insertion_us", "merge_us"])
        for n, t_ins, t_mrg in zip(SIZES, ins_us, mrg_us):
            writer.writerow([n, f"{t_ins:.2f}", f"{t_mrg:.2f}"])

    plt.figure(figsize=(9, 5.5))
    plt.plot(SIZES, ins_us, marker="o", linewidth=2, label="Сортировка прямым включением")
    plt.plot(SIZES, mrg_us, marker="s", linewidth=2, label="Сортировка слиянием")

    plt.title("Сравнение сортировок на малых значениях n")
    plt.xlabel("Количество элементов, n")
    plt.ylabel("Время (медиана), мкс")
    plt.grid(True, linestyle="--", alpha=0.6)
    plt.legend()
    plt.tight_layout()
    plt.savefig(PLOT_FILE, dpi=200)
    print(f"\nСохранено: {CSV_FILE} и {PLOT_FILE}")
    plt.show()


if __name__ == "__main__":
    main()