#include "stack.h"
#include <stdlib.h>

struct Node {
    int number;
    Node *next;
};

Node *new_node(int number)
{
    Node *node = malloc(sizeof(Node));
    if (node == NULL) {
        return NULL;
    }
    node->number = number;
    node->next = NULL;
    return node;
}

int value(Node *node)
{
    return node->number;
}

void push(Stack *stack, Node *node)
{
    node->next = stack->top;
    stack->top = node;
    stack->size++;
}

Node *pop(Stack *stack)
{
    if (stack->size == 0) {
        return NULL;
    }

    Node *node = stack->top;
    stack->top = node->next;
    node->next = NULL;
    stack->size--;
    return node;
}

void clear(Stack *stack)
{
    while (stack->size > 0) {
        free(pop(stack));
    }
}

void move_all(Stack *from, Stack *to)
{
    while (from->size > 0) {
        push(to, pop(from));
    }
}
