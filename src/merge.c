#include "sort.h"

static void merge(Stack *first, Stack *second, Stack *result)
{
    Stack temp = {0};

    while (first->size > 0 && second->size > 0) {
        if (value(first->top) <= value(second->top)) {
            push(&temp, pop(first));
        } else {
            push(&temp, pop(second));
        }
    }

    move_all(first, &temp);
    move_all(second, &temp);
    move_all(&temp, result);
}

void merge_sort(Stack *stack)
{
    if (stack->size < 2) {
        return;
    }

    Stack first = {0};
    Stack second = {0};
    Stack temp = {0};
    int middle = stack->size / 2;

    for (int i = 0; i < middle; i++) {
        push(&temp, pop(stack));
    }
    move_all(&temp, &first);
    move_all(stack, &temp);
    move_all(&temp, &second);

    merge_sort(&first);
    merge_sort(&second);
    merge(&first, &second, stack);
}
