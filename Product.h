#pragma once
#include "Date.h"

#define MAX_PRODUCT_NAME_LENGTH 20
#define PRODUCT_BARCODE_LENGTH 7
#define PRODUCT_BARCODE_SIZE (PRODUCT_BARCODE_LENGTH + 1)

typedef enum { eSH, eFZ, eFR, eFV, eNofProducts } ProductType;

typedef struct
{
    char name[MAX_PRODUCT_NAME_LENGTH + 1];
    char barcode[PRODUCT_BARCODE_SIZE];
    ProductType type;
    float price;
    int stock;
    Date expirationDate;

}Product;

void initProduct(Product* pProduct);
const char* getProductTypePrefix(ProductType type);
int isValidProductBarcode(const char* barcode);
int inputProductBarcode(char* barcode);
int inputProductDetails(Product* pProduct, ProductType type, const char* barcode);
void printProduct(const Product* pProduct);
void freeProduct(Product* pProduct);
