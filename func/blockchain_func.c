#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <openssl/sha.h>
#include "blockchain.h"

void calculateHash(const char* name, const char* prev_name, unsigned char* output) {
    SHA256_CTX ctx;
    SHA256_Init(&ctx);
    SHA256_Update(&ctx, name, strlen(name));
    if (prev_name != NULL) {
        SHA256_Update(&ctx, prev_name, strlen(prev_name));
    }
    SHA256_Final(output, &ctx);
}

Block* createBlock(const char* name, const unsigned char* hash) {
    Block* newBlock = (Block*)malloc(sizeof(Block));
    newBlock->name = (char*)malloc(strlen(name) + 1);
    strcpy(newBlock->name, name);
    memcpy(newBlock->hash, hash, 32);
    newBlock->prev = NULL;
    return newBlock;
}

void addBlock(Blockchain* bc, const char* name) {
    const char* prev_name = (bc->last != NULL) ? bc->last->name : NULL;
    unsigned char current_hash[32];
    calculateHash(name, prev_name, current_hash);
    Block* newBlock = createBlock(name, current_hash);
    newBlock->prev = bc->last;
    bc->last = newBlock;
}

void printBlock(Block* block) {
    if (block == NULL) return;
    printf("Name: %s\n", block->name);
    printf("Hash: ");
    for (int i = 0; i < 32; i++) printf("%02x", block->hash[i]);
    printf("\n");
}

void printBlockchain(Blockchain* bc) {
    if (bc->last == NULL) {
        printf("Blockchain is empty\n");
        return;
    }

    int count = 0;
    Block* cur = bc->last;
    while (cur) {
        count++;
        cur = cur->prev;
    }

    Block** blocks = (Block**)malloc(count * sizeof(Block*));
    cur = bc->last;
    for (int i = count - 1; i >= 0; i--) {
        blocks[i] = cur;
        cur = cur->prev;
    }

    for (int i = 0; i < count; i++) {
        printf("\n[%d]\n", i);
        printBlock(blocks[i]);
    }

    free(blocks);
}

bool verify(Blockchain* bc) {
    if (bc->last == NULL) return true;

    Block* cur = bc->last;
    while (cur) {
        const char* prev_name = (cur->prev != NULL) ? cur->prev->name : NULL;
        unsigned char computed[32];
        calculateHash(cur->name, prev_name, computed);
        if (memcmp(cur->hash, computed, 32) != 0) {
            return false;
        }
        cur = cur->prev;
    }

    return true;
}

void updateBlockHash(Block* block, const char* prev_name) {
    if (block == NULL) return;
    calculateHash(block->name, prev_name, block->hash);
}

void changeBlockName(Blockchain* bc, const char* old_name, const char* new_name) {
    if (bc->last == NULL) return;

    Block* cur = bc->last;
    while (cur) {
        if (strcmp(cur->name, old_name) == 0) {
            free(cur->name);
            cur->name = strdup(new_name);

            Block* temp = cur;
            while (temp) {
                const char* prev_name = (temp->prev != NULL) ? temp->prev->name : NULL;
                updateBlockHash(temp, prev_name);
                temp = temp->prev;
            }
            return;
        }
        cur = cur->prev;
    }
}

void freeBlockchain(Blockchain* bc) {
    Block* cur = bc->last;
    while (cur) {
        Block* temp = cur;
        cur = cur->prev;
        free(temp->name);
        free(temp);
    }
    bc->last = NULL;
}
