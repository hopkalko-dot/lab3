#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif

#include "input.h"
#include "sort.h"
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <time.h>
#endif

static double time_ms(void)
{
#ifdef _WIN32
    LARGE_INTEGER ticks, frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&ticks);
    return 1000.0 * ticks.QuadPart / frequency.QuadPart;
#else
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC, &time);
    return time.tv_sec * 1000.0 + time.tv_nsec / 1000000.0;
#endif
}

static int check_result(Stack *a, Stack *b, int size)
{
    if (a->size != size || b->size != size) {
        return 0;
    }

    while (a->size > 0) {
        Node *first = pop(a);
        Node *second = pop(b);
        int same = value(first) == value(second);
        int sorted = a->size == 0 || value(first) <= value(a->top);
        free(first);
        free(second);
        if (!same || !sorted) {
            return 0;
        }
    }
    return 1;
}

static int measure(int size, int run)
{
    char name[64];
    snprintf(name, sizeof(name), "data/input_%d.txt", size);
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        perror(name);
        return 0;
    }

    Stack a = {0};
    Stack b = {0};
    int first = read_row(file, &a);
    rewind(file);
    int second = read_row(file, &b);
    fclose(file);

    if (first != OK_ROW || second != OK_ROW || a.size != size || b.size != size) {
        clear(&a);
        clear(&b);
        return 0;
    }

    double start = time_ms();
    insertion_sort(&a);
    double middle = time_ms();
    merge_sort(&b);
    double finish = time_ms();

    int correct = check_result(&a, &b, size);
    clear(&a);
    clear(&b);
    if (correct) {
        printf("%d,%d,%.6f,%.6f\n", size, run, middle - start, finish - middle);
        fflush(stdout);
    }
    return correct;
}

int main(void)
{
    int sizes[] = {500, 1000, 2000, 3000, 5000, 7500, 10000,
                   15000, 20000, 25000, 30000, 40000, 50000};
    int count = sizeof(sizes) / sizeof(sizes[0]);

    puts("n,run,insertion_ms,merge_ms");
    for (int i = 0; i < count; i++) {
        for (int run = 1; run <= 3; run++) {
            if (!measure(sizes[i], run)) {
                fprintf(stderr, "Error: %d\n", sizes[i]);
                return 1;
            }
        }
    }
    return 0;
}
