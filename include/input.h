#ifndef INPUT_H
#define INPUT_H

#include <stdio.h>
#include "stack.h"

enum { END, OK_ROW, BAD_ROW, ERROR_ROW };

int read_row(FILE *file, Stack *stack);
int print_row(FILE *file, Stack *stack);

#endif
