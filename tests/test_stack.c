#include "stack.h"
#include <stdio.h>
#include <assert.h>

int main(void)
{
    Stack stack = {0};
    Stack temp = {0};
    assert(pop(&stack) == NULL);

    for (int i = 0; i < 50000; i++) {
        Node *node = new_node(i);
        assert(node != NULL);
        push(&stack, node);
    }

    move_all(&stack, &temp);
    assert(stack.size == 0);
    assert(temp.size == 50000);

    for (int i = 0; i < 50000; i++) {
        assert(value(temp.top) == i);
        push(&stack, pop(&temp));
    }

    clear(&stack);
    assert(stack.size == 0);
    assert(stack.top == NULL);
    puts("Stack OK");
    return 0;
}
