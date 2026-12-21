#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include "Inventory.h"
#include "General.h"

#define BARCODE_MIN_NUMBER 10000
#define BARCODE_NUMBER_RANGE 90000

Product* findProductByBarcode(const SuperMarket* pMarket, const char* barcode) {
    if (!pMarket || !barcode) return NULL;
    for (int i = 0; i < pMarket->productCount; i++) {
        if (strcmp(pMarket->products[i]->barcode, barcode) == 0) {
            return pMarket->products[i];
        }
    }
    return NULL;
}

static int generateUniqueBarcode(const SuperMarket* pMarket, ProductType type, char* barcode) {
    const char* prefix = getProductTypePrefix(type);
    int start = rand() % BARCODE_NUMBER_RANGE;

    for (int i = 0; i < BARCODE_NUMBER_RANGE; i++) {
        int number = BARCODE_MIN_NUMBER + (start + i) % BARCODE_NUMBER_RANGE;
        snprintf(barcode, PRODUCT_BARCODE_SIZE, "%s%05d", prefix, number);
        if (!findProductByBarcode(pMarket, barcode)) return 1;
    }
    return 0;
}

static int appendProduct(SuperMarket* pMarket, Product* pProduct) {
    Product** products = (Product**)realloc(
        pMarket->products, (pMarket->productCount + 1) * sizeof(*products));

    if (!products) return 0;
    pMarket->products = products;
    pMarket->products[pMarket->productCount++] = pProduct;
    return 1;
}

static int readProductType(ProductType* pType) {
    int choice;

    puts("Types: 1-SH Shelf, 2-FZ Frozen, 3-FR Fridge, 4-FV Fruit/Vegetable");
    if (!getIntInRange("Product type: ", 1, eNofProducts, &choice)) return 0;
    *pType = (ProductType)(choice - 1);
    return 1;
}

static int createNewProduct(SuperMarket* pMarket) {
    ProductType type;
    Product* pProduct;
    char barcode[PRODUCT_BARCODE_SIZE];

    if (!readProductType(&type) || !generateUniqueBarcode(pMarket, type, barcode)) return 0;
    pProduct = (Product*)malloc(sizeof(*pProduct));
    if (!pProduct) return 0;
    if (!inputProductDetails(pProduct, type, barcode)) {
        freeProduct(pProduct);
        return 0;
    }
    if (!appendProduct(pMarket, pProduct)) {
        freeProduct(pProduct);
        return 0;
    }
    printf("Generated barcode: %s\n", barcode);
    return 1;
}

static int addStockToProduct(SuperMarket* pMarket) {
    char barcode[PRODUCT_BARCODE_SIZE];
    Product* pProduct;
    int amount;
    int available;

    if (inputProductBarcode(barcode) <= 0) return 0;
    pProduct = findProductByBarcode(pMarket, barcode);
    if (!pProduct) {
        puts("No product has that barcode.");
        return 0;
    }
    available = INT_MAX - pProduct->stock;
    if (available < 1) {
        puts("The stock count cannot be increased further.");
        return 0;
    }
    if (!getIntInRange("Quantity to add: ", 1, available, &amount)) return 0;
    pProduct->stock += amount;
    return 1;
}

int addProduct(SuperMarket* pMarket) {
    int choice;

    if (!pMarket) return 0;
    if (!pMarket->productCount) return createNewProduct(pMarket);
    if (!getIntInRange("1-New product, 2-Restock existing product: ", 1, 2, &choice)) return 0;
    return choice == 1 ? createNewProduct(pMarket) : addStockToProduct(pMarket);
}

void printAllProducts(const SuperMarket* pMarket) {
    if (!pMarket) return;
    if (!pMarket->productCount) {
        puts("No products in the store.");
        return;
    }
    puts("\n------------------ PRODUCTS ------------------");
    for (int i = 0; i < pMarket->productCount; i++) {
        printProduct(pMarket->products[i]);
        puts("------------------------------------------------");
    }
}

int printProductByType(const SuperMarket* pMarket) {
    ProductType type;
    int found = 0;

    if (!pMarket || !readProductType(&type)) return 0;
    puts("\n---------------- PRODUCTS BY TYPE -------------");
    for (int i = 0; i < pMarket->productCount; i++) {
        if (pMarket->products[i]->type == type) {
            printProduct(pMarket->products[i]);
            found++;
        }
    }
    if (!found) puts("No products of this type.");
    return 1;
}
