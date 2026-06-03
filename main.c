#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "blockchain.h"

int main() {
    Blockchain* bc = (Blockchain*)malloc(sizeof(Blockchain));
    bc->last = NULL;

    addBlock(bc, "First");
    addBlock(bc, "Second");
    addBlock(bc, "Trird");

    printf("Оригинальный блокчейн:\n");
    printBlockchain(bc);

    printf("\nПроверка: %s\n", verify(bc) ? "Прошла" : "Не прошла");

    saveToFile(bc, "blockchain.txt");

    changeBlockName(bc, "Second", "Взломанный");

    printf("\nПосле взлома:\n");
    printBlockchain(bc);

    printf("\nПроверка: %s\n", verify(bc) ? "Прошла" : "Не прошла");

    freeBlockchain(bc);
    free(bc);

    return 0;
}
