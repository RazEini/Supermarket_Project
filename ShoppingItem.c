#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include  "ShoppingItem.h"


void printItem(const ShoppingItem* pItem) {
    if (!pItem) {
        return;
    }

    printf("Barcode: %s\n", pItem->barcode);
    printf("Price: %.2f\n", pItem->price);
    printf("Count: %d\n", pItem->count);
}

ShoppingItem* createItem(const char* barcode, float price, int count) {
    ShoppingItem* newItem;

    if (!barcode || strlen(barcode) != PRODUCT_BARCODE_LENGTH ||
        price <= 0 || count <= 0) {
        return NULL;
    }

    newItem = (ShoppingItem*)malloc(sizeof(ShoppingItem));
    if (!newItem) {
        return NULL;
    }

    memcpy(newItem->barcode, barcode, PRODUCT_BARCODE_LENGTH);
    newItem->barcode[PRODUCT_BARCODE_LENGTH] = '\0';
    newItem->price = price;
    newItem->count = count;

    return newItem;
}

void freeItem(ShoppingItem* pItem) {
    free(pItem);
}

