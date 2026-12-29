#include "stack.h"
#include "sort.h"
#include "timer.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define RESULT_FILE "result.txt"
#define ORIG_PREFIX "Исходный:"
#define LINE_SIZE 65536
#define HEADER_SIZE 32
#define WORD_SIZE 64
#define ANSWER_SIZE 32
#define MAX_PRINT_COUNT 50

void clear_stack(Stack *s);
void clear_stdin_line(void);
int is_saved_result_file(FILE *f);
int print_file_contents(FILE *f);
int write_stack_original(FILE *out, Stack *s);
int write_stack_from_top(FILE *out, Stack *s);
int parse_int( char *str, int *out);
int parse_line_to_stacks( char *line, Stack *s1, Stack *s2);
int load_from_file(FILE *f,  char *path, Stack *s1, Stack *s2, int *out_count);
int verify_and_clear_stacks(Stack *s1, Stack *s2);
int run_and_report(Stack *s_ins, Stack *s_merge, int count, int print_rows);

int main(int argc, char *argv[])
{
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    if (argc > 1) {
        if (argc != 3 || strcmp(argv[1], "--file") != 0) {
            fprintf(stderr, "Ошибка: неверные аргументы командной строки.\n");
            return 1;
        }

         char *path = argv[2];
        FILE *f = fopen(path, "r");
        if (f == NULL) {
            fprintf(stderr, "Ошибка: не удалось открыть файл '%s'.\n", path);
            return 1;
        }

        int saved_flag = is_saved_result_file(f);
        if (ferror(f)) {
            fprintf(stderr, "Ошибка чтения файла '%s'.\n", path);
            fclose(f);
            return 1;
        }

        rewind(f);
        if (saved_flag) {
            int ok = print_file_contents(f);
            if (!ok) {
                fprintf(stderr, "Ошибка чтения файла '%s'.\n", path);
            }
            fclose(f);
            return ok ? 0 : 1;
        }

        Stack s_ins = {NULL};
        Stack s_merge = {NULL};
        int count = 0;

        int loaded = load_from_file(f, path, &s_ins, &s_merge, &count);
        fclose(f);
        if (!loaded) {
            return 1;
        }

        return run_and_report(&s_ins, &s_merge, count, count <= MAX_PRINT_COUNT) ? 0 : 1;
    }

    char line[LINE_SIZE];
    char answer[ANSWER_SIZE];

    while (1) {
        printf("Введите целые числа через пробел:\n> ");
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nВвод завершён (EOF).\n");
            break;
        }
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            clear_stdin_line();
            fprintf(stderr, "Ошибка ввода: строка слишком длинная.\n");
            continue;
        }

        Stack s_ins = {NULL};
        Stack s_merge = {NULL};
        int count = parse_line_to_stacks(line, &s_ins, &s_merge);

        if (count == -2) {
            fprintf(stderr, "Ошибка: не хватило памяти.\n");
            return 1;
        } else if (count < 0) {
            fprintf(stderr, "Ошибка ввода: введите только целые числа в пределах int.\n");
        } else if (count == 0) {
            printf("Пустой ввод.\n");
        } else if (!run_and_report(&s_ins, &s_merge, count, 1)) {
            return 1;
        }

        printf("\nПовторить работу? (y/n): ");
        if (fgets(answer, sizeof(answer), stdin) == NULL) {
            printf("\nВвод завершён (EOF).\n");
            break;
        }
        if (strchr(answer, '\n') == NULL && !feof(stdin)) {
            clear_stdin_line();
        }
        if (answer[0] != 'y' && answer[0] != 'Y') {
            break;
        }
    }

    return 0;
}

void clear_stack(Stack *s)
{
    while (stack_pop(s, NULL)) {
    }
}

void clear_stdin_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int is_saved_result_file(FILE *f)
{
    char header[HEADER_SIZE] = {0};
    if (fgets(header, sizeof(header), f) == NULL) {
        return 0;
    }
    return strncmp(header, ORIG_PREFIX, strlen(ORIG_PREFIX)) == 0;
}

int print_file_contents(FILE *f)
{
    int ch;
    while ((ch = fgetc(f)) != EOF) {
        putchar(ch);
    }
    return !ferror(f);
}

int write_stack_original(FILE *out, Stack *s)
{
    Stack temp = {NULL};
    int val = 0;
    int ok = 1;

    while (stack_pop(s, &val)) {
        if (!stack_push(&temp, val)) {
            ok = 0;
            break;
        }
    }

    int first = 1;
    while (stack_pop(&temp, &val)) {
        if (ok) {
            if (!first) {
                fputc(' ', out);
            }
            fprintf(out, "%d", val);
            first = 0;
        }
        if (!stack_push(s, val)) {
            ok = 0;
        }
    }

    if (ok) {
        fputc('\n', out);
    }
    return ok;
}

int write_stack_from_top(FILE *out, Stack *s)
{
    Stack temp = {NULL};
    int val = 0;
    int first = 1;
    int ok = 1;

    while (stack_pop(s, &val)) {
        if (!first) {
            fputc(' ', out);
        }
        fprintf(out, "%d", val);
        first = 0;
        if (!stack_push(&temp, val)) {
            ok = 0;
            break;
        }
    }
    fputc('\n', out);

    while (stack_pop(&temp, &val)) {
        if (!stack_push(s, val)) {
            ok = 0;
        }
    }

    return ok;
}

int parse_int( char *str, int *out)
{
    if (str == NULL || *str == '\0' || isspace((unsigned char)*str)) {
        return 0;
    }

    char *end = NULL;
    errno = 0;
    long val = strtol(str, &end, 10);
    if (errno == ERANGE || end == str || *end != '\0') {
        return 0;
    }
    if (val < INT_MIN || val > INT_MAX) {
        return 0;
    }

    *out = (int)val;
    return 1;
}

int parse_line_to_stacks( char *line, Stack *s1, Stack *s2)
{
    if (line == NULL || s1 == NULL || s2 == NULL) {
        return -1;
    }

     char *p = line;
    char word[WORD_SIZE];
    int count = 0;

    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }

         char *start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p++;
        }

        size_t len = (size_t)(p - start);
        if (len >= WORD_SIZE) {
            clear_stack(s1);
            clear_stack(s2);
            return -1;
        }

        memcpy(word, start, len);
        word[len] = '\0';

        int val = 0;
        if (!parse_int(word, &val)) {
            clear_stack(s1);
            clear_stack(s2);
            return -1;
        }

        if (!stack_push(s1, val) || !stack_push(s2, val)) {
            clear_stack(s1);
            clear_stack(s2);
            return -2;
        }
        count++;
    }

    return count;
}

int load_from_file(FILE *f, char *path, Stack *s1, Stack *s2, int *out_count)
{
    char word[WORD_SIZE];
    int count = 0;
    int val = 0;

    while (fscanf(f, "%63s", word) == 1) {
        if (strlen(word) == WORD_SIZE - 1) {
            int next = fgetc(f);
            if (next != EOF && !isspace((unsigned char)next)) {
                fprintf(stderr, "Ошибка: слишком длинное слово в файле '%s'.\n", path);
                clear_stack(s1);
                clear_stack(s2);
                return 0;
            }
        }

        if (!parse_int(word, &val)) {
            fprintf(stderr, "Ошибка: некорректные данные '%s' в файле '%s'.\n", word, path);
            clear_stack(s1);
            clear_stack(s2);
            return 0;
        }

        if (!stack_push(s1, val) || !stack_push(s2, val)) {
            fprintf(stderr, "Ошибка: не хватило памяти.\n");
            clear_stack(s1);
            clear_stack(s2);
            return 0;
        }
        count++;
    }

    if (ferror(f)) {
        fprintf(stderr, "Ошибка чтения файла '%s'.\n", path);
        clear_stack(s1);
        clear_stack(s2);
        return 0;
    }

    if (count == 0) {
        fprintf(stderr, "Ошибка: в файле '%s' не найдено чисел.\n", path);
        return 0;
    }

    *out_count = count;
    return 1;
}

int verify_and_clear_stacks(Stack *s1, Stack *s2)
{
    int v1 = 0;
    int v2 = 0;
    int ok = 1;

    while (1) {
        int h1 = stack_pop(s1, &v1);
        int h2 = stack_pop(s2, &v2);
        if (!h1 && !h2) {
            break;
        }
        if (h1 != h2 || v1 != v2) {
            ok = 0;
        }
    }

    return ok;
}

int run_and_report(Stack *s_ins, Stack *s_merge, int count, int print_rows)
{
    FILE *out = fopen(RESULT_FILE, "w");
    if (out != NULL) {
        fprintf(out, "%s ", ORIG_PREFIX);
        if (!write_stack_original(out, s_ins)) {
            fclose(out);
            clear_stack(s_ins);
            clear_stack(s_merge);
            fprintf(stderr, "Ошибка: не хватило памяти при сохранении исходного стека.\n");
            return 0;
        }
    } else {
        fprintf(stderr, "Предупреждение: не удалось открыть '%s' для записи.\n", RESULT_FILE);
    }

    printf("Элементов: %d\n", count);
    if (print_rows) {
        printf("%s ", ORIG_PREFIX);
        if (!write_stack_original(stdout, s_ins)) {
            if (out != NULL) {
                fclose(out);
            }
            clear_stack(s_ins);
            clear_stack(s_merge);
            fprintf(stderr, "Ошибка: не хватило памяти при выводе исходного стека.\n");
            return 0;
        }
    }

    Timer timer;

    timer_start(&timer);
    insertion_sort(s_ins);
    double ins_time = timer_stop(&timer);

    timer_start(&timer);
    merge_sort(s_merge);
    double merge_time = timer_stop(&timer);

    int saved = 0;
    if (out != NULL) {
        fprintf(out, "Сортировка прямым включением: ");
        int ok_ins = write_stack_from_top(out, s_ins);
        fprintf(out, "Сортировка слиянием:          ");
        int ok_mrg = write_stack_from_top(out, s_merge);

        if (!ok_ins || !ok_mrg) {
            fclose(out);
            clear_stack(s_ins);
            clear_stack(s_merge);
            fprintf(stderr, "Ошибка: не хватило памяти при сохранении результата.\n");
            return 0;
        }

        int write_err = ferror(out);
        if (fclose(out) == 0 && !write_err) {
            saved = 1;
        } else {
            fprintf(stderr, "Предупреждение: ошибка записи в файл '%s'.\n", RESULT_FILE);
        }
    }

    if (print_rows) {
        printf("Сортировка прямым включением: ");
        int ok_ins = write_stack_from_top(stdout, s_ins);
        printf("Сортировка слиянием:          ");
        int ok_mrg = write_stack_from_top(stdout, s_merge);
        if (!ok_ins || !ok_mrg) {
            clear_stack(s_ins);
            clear_stack(s_merge);
            fprintf(stderr, "Ошибка: не хватило памяти при выводе результата.\n");
            return 0;
        }
    }

    if (!verify_and_clear_stacks(s_ins, s_merge)) {
        fprintf(stderr, "Внимание: результаты сортировок не совпали!\n");
    }

    printf("Время сортировки прямым включением: %.6f сек\n", ins_time);
    printf("Время сортировки слиянием:          %.6f сек\n", merge_time);
    if (saved) {
        printf("Результат записан в '%s'.\n", RESULT_FILE);
    }

    return 1;
}