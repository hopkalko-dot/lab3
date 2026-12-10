#ifndef FILEIO_H
#define FILEIO_H

#include "deque.h"

void write_original_to_file(const char* filename, Deque* dq);
void write_sorted_to_file(const char* filename, Deque* dq);
void display_from_file(const char* filename);

#endif