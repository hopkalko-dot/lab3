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
