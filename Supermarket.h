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
int addProduct(SuperMarket* pMarket);
int addCustomer(SuperMarket* pMarket);
int customerIdExists(const SuperMarket* pMarket, const char* id);

int printProductByType(const SuperMarket* pMarket);
void printAllProducts(const SuperMarket* pMarket);
void printAllCustomers(const SuperMarket* pMarket);

Product* findProductByBarcode(const SuperMarket* pMarket, const char* barcode);

void freeMarket(SuperMarket* pMarket);
void freeProducts(SuperMarket* pMarket);
void freeCustomers(SuperMarket* pMarket);
