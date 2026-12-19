#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "ShoppingCart.h"

void initCart(ShoppingCart* pCart) {
    if (!pCart) return;
    pCart->items = NULL;
    pCart->distinctItems = 0;
}

static int findItemIndex(const ShoppingCart* pCart, const char* barcode) {
    for (int i = 0; i < pCart->distinctItems; i++) {
        if (strcmp(pCart->items[i]->barcode, barcode) == 0) return i;
    }
    return -1;
}

static int appendNewItem(ShoppingCart* pCart, const char* barcode, float price, int count) {
    ShoppingItem** items;
    ShoppingItem* item;

    item = createItem(barcode, price, count);
    if (!item) return 0;
    items = (ShoppingItem**)realloc(
        pCart->items, (pCart->distinctItems + 1) * sizeof(*items));
    if (!items) {
        freeItem(item);
        return 0;
    }
    pCart->items = items;
    pCart->items[pCart->distinctItems] = item;
    pCart->distinctItems++;
    return 1;
}

int addItemToCart(ShoppingCart* pCart, const char* barcode, float price, int count) {
    int index;

    if (!pCart || !barcode || count <= 0) return 0;
    index = findItemIndex(pCart, barcode);
    if (index < 0) return appendNewItem(pCart, barcode, price, count);
    if (pCart->items[index]->count > INT_MAX - count) return 0;
    pCart->items[index]->count += count;
    return 1;
}

float calcCartTotal(const ShoppingCart* pCart) {
    float total = 0.0f;

    if (!pCart) return 0.0f;
    for (int i = 0; i < pCart->distinctItems; i++) {
        total += pCart->items[i]->price * pCart->items[i]->count;
    }
    return total;
}

float printShoppingCart(const ShoppingCart* pCart) {
    float total;

    if (!pCart) return 0.0f;
    puts("Shopping cart:");
    for (int i = 0; i < pCart->distinctItems; i++) {
        printItem(pCart->items[i]);
    }
    total = calcCartTotal(pCart);
    printf("Total: %.2f\n", total);
    return total;
}

void emptyShoppingCart(ShoppingCart* pCart) {
    if (!pCart) return;
    for (int i = 0; i < pCart->distinctItems; i++) {
        freeItem(pCart->items[i]);
    }
    free(pCart->items);
    pCart->items = NULL;
    pCart->distinctItems = 0;
}

void freeShoppingCart(ShoppingCart* pCart) {
    if (!pCart) return;
    emptyShoppingCart(pCart);
    free(pCart);
}
