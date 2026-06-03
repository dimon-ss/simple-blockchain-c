#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <stdbool.h>

typedef struct Block {
    char* name;
    unsigned char hash[32];
    struct Block* prev;
} Block;

typedef struct Blockchain {
    Block* last;
} Blockchain;

Block* createBlock(const char* name, const unsigned char* hash);
void calculateHash(const char* name, const char* prev_name, unsigned char* output);
void addBlock(Blockchain* bc, const char* name);
void printBlock(Block* block);
void printBlockchain(Blockchain* bc);
void saveToFile(Blockchain* bc, const char* filename);
void updateBlockHash(Block* block, const char* prev_name);
void changeBlockName(Blockchain* bc, const char* old_name, const char* new_name);
bool verify(Blockchain* bc);
void freeBlockchain(Blockchain* bc);

#endif
