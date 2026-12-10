#include "fileio.h"
#include <stdio.h>

void write_original_to_file(const char* filename, Deque* dq) {
    FILE* f = fopen(filename, "w");
    if (!f) {
        printf("Не удалось открыть %s\n", filename);
        return;
    }
    write_deque_to_file(f, dq);
    fprintf(f, "\n");
    fclose(f);
}

void write_sorted_to_file(const char* filename, Deque* dq) {
    FILE* f = fopen(filename, "a");
    if (!f) {
        printf("Не удалось открыть %s\n", filename);
        return;
    }
    write_deque_to_file(f, dq);
    fprintf(f, "\n");
    fclose(f);
}

void display_from_file(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) {
        printf("Файл %s не найден\n", filename);
        return;
    }

    char line[4096];
    printf("Предыдущий введенный ряд:\n");
    if (fgets(line, sizeof(line), f))
        printf("%s", line);
    else
        printf("(пусто)\n");

    printf("Отсортированный ряд:\n");
    if (fgets(line, sizeof(line), f))
        printf("%s", line);
    else
        printf("(пусто)\n");

    fclose(f);
}