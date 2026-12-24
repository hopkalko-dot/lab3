#include "program.h"
#include "input.h"
#include "sort.h"
#include <string.h>

static int show_file(const char *name)
{
    FILE *file = fopen(name, "r");
    if (file == NULL) {
        perror(name);
        return 1;
    }

    Stack original = {0};
    Stack sorted = {0};
    int first = read_row(file, &original);
    int second = read_row(file, &sorted);
    fclose(file);

    int error = first != OK_ROW || second != OK_ROW || original.size != sorted.size;
    if (error) {
        puts("В файле нужны две строки чисел одинаковой длины.");
    } else {
        printf("Исходный ряд: ");
        print_row(stdout, &original);
        printf("Отсортированный ряд: ");
        print_row(stdout, &sorted);
    }

    clear(&original);
    clear(&sorted);
    return error;
}

static int sort_and_save(Stack *stack)
{
    FILE *file = fopen("result.txt", "w");
    if (file == NULL) {
        perror("result.txt");
        return 0;
    }

    printf("Исходный ряд: ");
    print_row(stdout, stack);
    int first = print_row(file, stack);

    insertion_sort(stack);

    printf("Отсортированный ряд: ");
    print_row(stdout, stack);
    int second = print_row(file, stack);

    if (fclose(file) != 0 || !first || !second) {
        puts("Не удалось записать результат.");
        return 0;
    }
    puts("Результат записан в result.txt");
    return 1;
}
