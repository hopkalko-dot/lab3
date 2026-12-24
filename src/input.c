#include "input.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdlib.h>

static int add_number(Stack *stack, char *word)
{
    char *end;
    errno = 0;
    long number = strtol(word, &end, 10);
    if (*end != '\0' || errno == ERANGE || number < INT_MIN || number > INT_MAX) {
        return BAD_ROW;
    }

    Node *node = new_node((int)number);
    if (node == NULL) {
        return ERROR_ROW;
    }
    push(stack, node);
    return OK_ROW;
}

int read_row(FILE *file, Stack *stack)
{
    Stack temp = {0};
    char word[64];
    int length = 0;
    int status = OK_ROW;
    int ch = fgetc(file);

    while (ch != EOF && ch != '\n') {
        if (isspace(ch)) {
            if (length > 0) {
                word[length] = '\0';
                status = add_number(&temp, word);
                length = 0;
            }
        } else if (length == 63 || ch == 0) {
            status = BAD_ROW;
        } else {
            word[length++] = (char)ch;
        }

        if (status != OK_ROW) {
            while (ch != EOF && ch != '\n') {
                ch = fgetc(file);
            }
            break;
        }
        ch = fgetc(file);
    }

    if (status == OK_ROW && length > 0) {
        word[length] = '\0';
        status = add_number(&temp, word);
    }
    if (ferror(file)) {
        status = ERROR_ROW;
    }
    if (status != OK_ROW) {
        clear(&temp);
        return status;
    }
    if (temp.size == 0) {
        return ch == EOF ? END : BAD_ROW;
    }

    move_all(&temp, stack);
    return OK_ROW;
}

int print_row(FILE *file, Stack *stack)
{
    Stack temp = {0};
    while (stack->size > 0) {
        Node *node = pop(stack);
        push(&temp, node);
        fprintf(file, "%d", value(node));
        if (stack->size > 0) {
            fputc(' ', file);
        }
    }
    fputc('\n', file);
    move_all(&temp, stack);
    return !ferror(file);
}
