#include <stdint.h>
#include <stdio.h>
#include "sizes.h"

int main(void)
{
    for (int i = 0; i < count; i++) {
        int size = sizes[i];
        char name[64];
        snprintf(name, sizeof(name), "data/input_%d.txt", size);
        FILE *file = fopen(name, "wb");
        if (file == NULL) {
            perror(name);
            return 1;
        }

        uint32_t seed = 42 + size;
        for (int j = 0; j < size; j++) {
            seed = 1664525u * seed + 1013904223u;
            int number = (int)(seed % 200001u) - 100000;
            fprintf(file, "%d", number);
            if (j + 1 < size) {
                fputc(' ', file);
            }
        }
        fputc('\n', file);
        if (fclose(file) != 0) {
            return 1;
        }
    }
    return 0;
}
