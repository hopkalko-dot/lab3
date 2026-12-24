#ifndef STACK_H
#define STACK_H

typedef struct Node Node;

typedef struct {
    Node *top;
    int size;
} Stack;

Node *new_node(int number);
int value(Node *node);
void push(Stack *stack, Node *node);
Node *pop(Stack *stack);
void clear(Stack *stack);
void move_all(Stack *from, Stack *to);

#endif
