#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "blockchain.h"

void test_add_and_verify(void) {
    Blockchain* bc = (Blockchain*)malloc(sizeof(Blockchain));
    bc->last = NULL;
    
    addBlock(bc, "Первый");
    addBlock(bc, "Второй");
    addBlock(bc, "Третий");
    
    assert(bc->last != NULL);
    assert(strcmp(bc->last->name, "Третий") == 0);
    assert(verify(bc) == true);
    
    freeBlockchain(bc);
    free(bc);
}

void test_verify_fail_after_hack(void) {
    Blockchain* bc = (Blockchain*)malloc(sizeof(Blockchain));
    bc->last = NULL;
    
    addBlock(bc, "A");
    addBlock(bc, "B");
    addBlock(bc, "C");
    
    Block* cur = bc->last;
    while (cur) {
        if (strcmp(cur->name, "B") == 0) {
            free(cur->name);
            cur->name = strdup("X");
            break;
        }
        cur = cur->prev;
    }
    
    assert(verify(bc) == false);
    
    freeBlockchain(bc);
    free(bc);
}

void test_change_block_name(void) {
    Blockchain* bc = (Blockchain*)malloc(sizeof(Blockchain));
    bc->last = NULL;
    
    addBlock(bc, "Старое");
    changeBlockName(bc, "Старое", "Новое");
    assert(strcmp(bc->last->name, "Новое") == 0);
    changeBlockName(bc, "Несуществующее", "Что-то");
    
    freeBlockchain(bc);
    free(bc);
}

void test_save_to_file(void) {
    Blockchain* bc = (Blockchain*)malloc(sizeof(Blockchain));
    bc->last = NULL;
    
    addBlock(bc, "Тест1");
    addBlock(bc, "Тест2");
    
    saveToFile(bc, "test.txt");
    
    FILE* f = fopen("test.txt", "r");
    assert(f != NULL);
    
    int count;
    fscanf(f, "%d\n", &count);
    assert(count == 2);
    
    fclose(f);
    remove("test.txt");
    
    freeBlockchain(bc);
    free(bc);
}

void test_print(void) {
    Blockchain* bc = (Blockchain*)malloc(sizeof(Blockchain));
    bc->last = NULL;
    
    addBlock(bc, "ДляВывода");
    addBlock(bc, "ИЕще");
    
    printBlock(bc->last);
    printBlock(NULL);
    printBlockchain(bc);
    
    freeBlockchain(bc);
    free(bc);
}

int main(void) {
    printf("\nТЕСТЫ\n\n");
    
    test_add_and_verify();
    test_verify_fail_after_hack();
    test_change_block_name();
    test_save_to_file();
    test_print();
    
    printf("\nВСЕ ТЕСТЫ ПРОШЛИ\n");
    return 0;
}
