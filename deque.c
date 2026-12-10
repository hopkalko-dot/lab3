#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

struct Deque {
    Node* front;
    Node* back;
    int size;
};

Deque* create_deque(void) {
    Deque* dq = (Deque*)malloc(sizeof(Deque));
    if (!dq) {
        printf("Ошибка памяти\n");
        exit(1);
    }
    dq->front = NULL;
    dq->back = NULL;
    dq->size = 0;
    return dq;
}

void destroy_deque(Deque* dq) {
    if (!dq) return;
    Node* cur = dq->front;
    while (cur) {
        Node* next = cur->next;
        free(cur);
        cur = next;
    }
    free(dq);
}

void push_back(Deque* dq, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) {
        printf("Ошибка памяти\n");
        exit(1);
    }
    node->data = value;
    node->next = NULL;
    node->prev = dq->back;

    if (dq->back)
        dq->back->next = node;
    else
        dq->front = node;

    dq->back = node;
    dq->size++;
}

void push_front(Deque* dq, int value) {
    Node* node = (Node*)malloc(sizeof(Node));
    if (!node) {
        printf("Ошибка памяти\n");
        exit(1);
    }
    node->data = value;
    node->prev = NULL;
    node->next = dq->front;

    if (dq->front)
        dq->front->prev = node;
    else
        dq->back = node;

    dq->front = node;
    dq->size++;
}

int is_empty(Deque* dq) {
    return dq->size == 0;
}

int get_size(Deque* dq) {
    return dq->size;
}

static Node* get_node_at(Deque* dq, int index) {
    if (index < 0 || index >= dq->size) return NULL;
    Node* cur = dq->front;
    for (int i = 0; i < index; i++)
        cur = cur->next;
    return cur;
}

int get_at(Deque* dq, int index) {
    Node* node = get_node_at(dq, index);
    if (!node) {
        printf("Неверный индекс %d\n", index);
        return 0;
    }
    return node->data;
}

void set_at(Deque* dq, int index, int value) {
    Node* node = get_node_at(dq, index);
    if (node)
        node->data = value;
}

void swap_adjacent_nodes(Deque* dq, int i) {
    if (!dq || i < 0 || i >= dq->size - 1) return;

    Node* a = get_node_at(dq, i);
    Node* b = a->next;

    Node* a_prev = a->prev;
    Node* b_next = b->next;

    if (a_prev)
        a_prev->next = b;
    else
        dq->front = b;

    if (b_next)
        b_next->prev = a;
    else
        dq->back = a;

    b->prev = a_prev;
    b->next = a;
    a->prev = b;
    a->next = b_next;
}

void print_deque(Deque* dq) {
    if (is_empty(dq)) {
        printf("(пусто)\n");
        return;
    }
    Node* cur = dq->front;
    while (cur) {
        printf("%d ", cur->data);
        cur = cur->next;
    }
    printf("\n");
}

void write_deque_to_file(FILE* file, Deque* dq) {
    if (!file || is_empty(dq)) return;
    Node* cur = dq->front;
    while (cur) {
        fprintf(file, "%d ", cur->data);
        cur = cur->next;
    }
}