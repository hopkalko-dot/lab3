#include "sort.h"

void insertion_sort(Stack *stack)
{
    Stack sorted = {0};
    Stack temp = {0};

    while (stack->size > 0) {
        Node *node = pop(stack);
        while (sorted.size > 0 && value(sorted.top) > value(node)) {
            push(&temp, pop(&sorted));
        }
        push(&sorted, node);
        move_all(&temp, &sorted);
    }

    move_all(&sorted, stack);
}
