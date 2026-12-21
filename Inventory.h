#pragma once
#include "Supermarket.h"

int addProduct(SuperMarket* pMarket);
int printProductByType(const SuperMarket* pMarket);
void printAllProducts(const SuperMarket* pMarket);
Product* findProductByBarcode(const SuperMarket* pMarket, const char* barcode);
