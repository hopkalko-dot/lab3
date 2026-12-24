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
