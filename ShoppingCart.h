#pragma once
#include "ShoppingItem.h"

typedef struct
{
    ShoppingItem** items;
    int distinctItems;
	
}ShoppingCart;

void initCart(ShoppingCart* pCart);
float calcCartTotal(const ShoppingCart* pCart);
float printShoppingCart(const ShoppingCart* pCart);
int addItemToCart(ShoppingCart* pCart, const char* barcode, float price, int count);
void emptyShoppingCart(ShoppingCart* pCart);
void freeShoppingCart(ShoppingCart* pCart);