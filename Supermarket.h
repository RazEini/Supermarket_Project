#pragma once
#include "Customer.h"
#include "Product.h"
#include "ShoppingCart.h"

typedef struct
{
    char* storeName;
    Customer* customers;
    int customerCount;
    Product** products;
    int productCount;

}SuperMarket;

int initSuperMarket(SuperMarket* pMarket);
int runSuperMarket(SuperMarket* pMarket);
void printSuperMarket(const SuperMarket* pMarket);

void freeMarket(SuperMarket* pMarket);
void freeProducts(SuperMarket* pMarket);
void freeCustomers(SuperMarket* pMarket);
