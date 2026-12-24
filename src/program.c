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

static int repeat(void)
{
    while (1) {
        printf("Повторить? 1 - да, 0 - нет: ");
        fflush(stdout);
        Stack answer = {0};
        int status = read_row(stdin, &answer);
        if (status == END || status == ERROR_ROW) {
            return 0;
        }

        int choice = -1;
        if (answer.size == 1) {
            choice = value(answer.top);
        }
        clear(&answer);
        if (choice == 0 || choice == 1) {
            return choice;
        }
        puts("Введите 1 или 0.");
    }
}

int run(int argc, char **argv)
{
    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        return show_file(argv[2]);
    }
    if (argc != 1) {
        printf("Запуск: %s [--file имя_файла]\n", argv[0]);
        return 1;
    }

    while (1) {
        Stack numbers = {0};
        printf("Введите целые числа через пробел: ");
        fflush(stdout);
        int status = read_row(stdin, &numbers);
        if (status == END) {
            return 0;
        }
        if (status == ERROR_ROW) {
            puts("Ошибка чтения или недостаточно памяти.");
            return 1;
        }
        if (status == BAD_ROW) {
            puts("Неверный ввод. Попробуйте ещё раз.");
            continue;
        }

        int saved = sort_and_save(&numbers);
        clear(&numbers);
        if (!saved) {
            return 1;
        }
        if (!repeat()) {
            return 0;
        }
    }
}
