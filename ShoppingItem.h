#pragma once
#include "Product.h"

typedef struct
{
    char barcode[PRODUCT_BARCODE_SIZE];
    float price;
    int count;
	
}ShoppingItem;

void printItem(const ShoppingItem* pItem);
ShoppingItem* createItem(const char* barcode, float price, int count);
void freeItem(ShoppingItem* pItem);
