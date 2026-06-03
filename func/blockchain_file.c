#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "blockchain.h"

void saveToFile(Blockchain* bc, const char* filename) {
    FILE* f = fopen(filename, "w");

    int count = 0;
    Block* cur = bc->last;
    while (cur) {
        count++;
        cur = cur->prev;
    }

    fprintf(f, "%d\n", count);

    Block** blocks = (Block**)malloc(count * sizeof(Block*));
    cur = bc->last;
    for (int i = count - 1; i >= 0; i--) {
        blocks[i] = cur;
        cur = cur->prev;
    }

    for (int i = 0; i < count; i++) {
        fprintf(f, "%s\n", blocks[i]->name);
        for (int j = 0; j < 32; j++) {
            fprintf(f, "%02x", blocks[i]->hash[j]);
        }
        fprintf(f, "\n");
    }

    free(blocks);
    fclose(f);
}
