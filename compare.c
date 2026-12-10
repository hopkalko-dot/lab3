#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "sort.h"

#ifdef _WIN32
#include <windows.h>
#endif

void generate_random_array(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}


void copy_array(int src[], int dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}


void write_test_file(const char* filename, int arr[], int n) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) return;
    for (int i = 0; i < n; i++) {
        fprintf(file, "%d ", arr[i]);
    }
    fprintf(file, "\n");
    fclose(file);
}

int main(void) {
    #ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    #endif
    srand(time(NULL));

    int sizes[] = {100, 500, 1000, 2000, 5000, 10000, 15000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);

    printf("Сравнение сортировки пузырьком и пирамидальной сортировки\n");
    printf("Размер\tПузырёк (сек)\tКуча (сек)\n");
    printf("----------------------------------------\n");

    for (int s = 0; s < num_sizes; s++) {
        int n = sizes[s];
        int* original = (int*)malloc(n * sizeof(int));
        int* arr_bubble = (int*)malloc(n * sizeof(int));
        int* arr_heap = (int*)malloc(n * sizeof(int));

        if (!original || !arr_bubble || !arr_heap) {
            printf("Ошибка памяти для размера %d\n", n);
            continue;
        }

        generate_random_array(original, n);
        copy_array(original, arr_bubble, n);
        copy_array(original, arr_heap, n);

        // Сохраняем тестовый файл
        char filename[64];
        snprintf(filename, sizeof(filename), "test_data_%d.txt", n);
        write_test_file(filename, original, n);

        // Замер пузырька
        clock_t start = clock();
        bubble_sort_array(arr_bubble, n);
        clock_t end = clock();
        double time_bubble = (double)(end - start) / CLOCKS_PER_SEC;

        // Замер пирамидальной
        start = clock();
        heap_sort(arr_heap, n);
        end = clock();
        double time_heap = (double)(end - start) / CLOCKS_PER_SEC;

        printf("%d\t%.6f\t\t%.6f\n", n, time_bubble, time_heap);

        free(original);
        free(arr_bubble);
        free(arr_heap);
    }

    return 0;
}