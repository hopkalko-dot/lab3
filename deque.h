#ifndef DEQUE_H
#define DEQUE_H

#include <stdio.h>

typedef struct Deque Deque;
Deque* create_deque(void);
void destroy_deque(Deque* dq);
void push_back(Deque* dq, int value);
void push_front(Deque* dq, int value);
int is_empty(Deque* dq);
int get_size(Deque* dq);
int get_at(Deque* dq, int index);
void set_at(Deque* dq, int index, int value);
void swap_adjacent_nodes(Deque* dq, int i);
void print_deque(Deque* dq);
void write_deque_to_file(FILE* file, Deque* dq);
#endif