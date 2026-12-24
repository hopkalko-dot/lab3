#include "input.h"
#include "sort.h"
#include <assert.h>
#include <limits.h>

static void check(int numbers[], int count, int method)
{
    Stack stack = {0};
    Stack done = {0};
    Node *nodes[10];
    int used[10] = {0};

    for (int i = count - 1; i >= 0; i--) {
        nodes[i] = new_node(numbers[i]);
        assert(nodes[i] != NULL);
        push(&stack, nodes[i]);
    }

    if (method == 1) {
        insertion_sort(&stack);
    } else {
        merge_sort(&stack);
    }

    assert(stack.size == count);
    for (int i = 0; i < count; i++) {
        int min = -1;
        for (int j = 0; j < count; j++) {
            if (used[j] == 0 && (min == -1 || numbers[j] < numbers[min])) {
                min = j;
            }
        }

        assert(stack.top == nodes[min]);
        assert(value(stack.top) == numbers[min]);
        used[min] = 1;
        push(&done, pop(&stack));
    }

    assert(stack.top == NULL);
    clear(&done);
}

static void check_input(void)
{
    Stack stack = {0};
    FILE *file = tmpfile();
    assert(file != NULL);
    fputs("\n1 2a 3\n99999999999999999999\n-2 4 7", file);
    rewind(file);
    for (int i = 0; i < 3; i++) {
        int status = read_row(file, &stack);
        assert(status == BAD_ROW);
        assert(stack.size == 0);
    }

    int status = read_row(file, &stack);
    assert(status == OK_ROW);
    assert(stack.size == 3);
    assert(value(stack.top) == -2);
    Node *first = stack.top;
    rewind(file);
    print_row(file, &stack);
    assert(stack.top == first);
    assert(stack.size == 3);
    clear(&stack);
    fclose(file);
}

int main(void)
{
    int mixed[] = {7, -1, 7, INT_MIN, 0, INT_MAX, -1, 7, 2};
    int reverse[] = {9, 7, 3, 0, -1};
    int sorted[] = {-5, -4, 0, 0, 9};

    for (int method = 1; method <= 2; method++) {
        check(mixed, 0, method);
        check(mixed, 1, method);
        check(mixed, 9, method);
        check(reverse, 5, method);
        check(sorted, 5, method);

        int numbers[7];
        for (int i = 0; i < 2187; i++) {
            int code = i;
            for (int j = 0; j < 7; j++) {
                numbers[j] = code % 3 - 1;
                code = code / 3;
            }
            check(numbers, 7, method);
        }
    }

    check_input();
    puts("4384 sort tests OK");
    return 0;
}
