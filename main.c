#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "deque.h"
#include "sort.h"
#include "fileio.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define MAX_LINE 4096
#define DEFAULT_FILE "result.txt"

void clear_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int is_valid_int(const char* str) {
    if (str == NULL || *str == '\0') return 0;
    
    int i = 0;
    if (str[0] == '-' || str[0] == '+') i++;
    if (str[i] == '\0') return 0;
    
    for (; str[i] != '\0'; i++) {
        if (!isdigit((unsigned char)str[i])) return 0;
    }
    return 1;
}

int fill_deque_from_input(Deque* dq) {
    char line[MAX_LINE];
    char* token;

    printf("Введите последовательность чисел через пробел: ");
    if (fgets(line, sizeof(line), stdin) == NULL)
        return 0;

    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        clear_line();
        return 0;
    }

    token = strtok(line, " \t\n");
    while (token != NULL) {
        if (!is_valid_int(token)) {
            printf("Ошибка: \"%s\" не является целым числом.\n", token);
            return 0;
        }
        push_back(dq, atoi(token));
        token = strtok(NULL, " \t\n");
    }

    return 1;
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    if (argc == 3 && strcmp(argv[1], "--file") == 0) {
        display_from_file(argv[2]);
        return 0;
    }

    if (argc > 1) {
        printf("Использование:\n");
        printf("  %s\n", argv[0]);
        printf("  %s --file имя_файла\n", argv[0]);
        return 1;
    }

    char answer;
    do {
        Deque* dq = create_deque();

        if (!fill_deque_from_input(dq)) {
            printf("Ввод отклонён.\n");
            destroy_deque(dq);
            continue;
        }

        if (is_empty(dq)) {
            printf("Вы ничего не ввели.\n");
        } else {
            printf("Исходный ряд: ");
            print_deque(dq);

            write_original_to_file(DEFAULT_FILE, dq);
            bubble_sort_deque(dq);

            printf("Отсортированный ряд: ");
            print_deque(dq);

            write_sorted_to_file(DEFAULT_FILE, dq);
            printf("Данные сохранены в %s\n", DEFAULT_FILE);
        }

        destroy_deque(dq);

        printf("\nПовторить работу? (y/n): ");
        scanf(" %c", &answer);
        clear_line();

    } while (answer == 'y' || answer == 'Y');

    printf("Завершение работы.\n");
    return 0;
}