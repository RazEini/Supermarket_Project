#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "Supermarket.h"
#include "Inventory.h"
#include "CustomerManagement.h"
#include "Shopping.h"
#include "General.h"
#include "main.h"

void printSuperMarket(const SuperMarket* pMarket) {
    if (!pMarket) return;
    puts("\n==================== STORE ====================");
    printf("Store: %s\nCustomers: %d\nProducts: %d\n",
        pMarket->storeName, pMarket->customerCount, pMarket->productCount);
    puts("------------------------------------------------");
}

static int readMenuOption(int* pOption) {
    puts("\n================================================");
    puts("                  SUPERMARKET MENU");
    puts("================================================");
    puts(" 1-Show store        2-Add product");
    puts(" 3-Add customer      4-Start shopping");
    puts(" 5-Print cart        6-Pay/cancel");
    puts(" 7-Products by type  8-Exit");
    puts("------------------------------------------------");
    if (!getIntInRange("Option: ", 1, eExit, pOption)) {
        if (feof(stdin)) {
            *pOption = eExit;
            return 1;
        }
        return 0;
    }
    return 1;
}

static int handleMenuOption(SuperMarket* pMarket, int option) {
    switch (option) {
    case eShowSuperMarket:
        printSuperMarket(pMarket);
        printAllProducts(pMarket);
        printAllCustomers(pMarket);
        return 1;
    case eAddProduct: return addProduct(pMarket);
    case eAddCustomer: return addCustomer(pMarket);
    case eCustomerDoShopping: return startShopping(pMarket);
    case ePrintCart: return printCustomerCart(pMarket);
    case eCustomerManageShoppingCart: return manageCustomerCart(pMarket);
    case ePrintProductByType: return printProductByType(pMarket);
    default: return 0;
    }
}

int initSuperMarket(SuperMarket* pMarket) {
    if (!pMarket) return 0;
    pMarket->storeName = NULL;
    pMarket->customers = NULL;
    pMarket->customerCount = 0;
    pMarket->products = NULL;
    pMarket->productCount = 0;
    srand((unsigned int)time(NULL));
    pMarket->storeName = createDynStr("store name");
    return pMarket->storeName != NULL;
}

int runSuperMarket(SuperMarket* pMarket) {
    int option;

    if (!pMarket) return 0;
    while (readMenuOption(&option)) {
        if (option == eExit) {
            if (!resolvePendingCarts(pMarket)) return 0;
            puts("Goodbye.");
            return 1;
        }
        if (!handleMenuOption(pMarket, option)) puts("Operation was not completed.");
    }
    return 0;
}

void freeProducts(SuperMarket* pMarket) {
    if (!pMarket) return;
    for (int i = 0; i < pMarket->productCount; i++) freeProduct(pMarket->products[i]);
    free(pMarket->products);
    pMarket->products = NULL;
    pMarket->productCount = 0;
}

void freeCustomers(SuperMarket* pMarket) {
    if (!pMarket) return;
    for (int i = 0; i < pMarket->customerCount; i++) freeCustomer(&pMarket->customers[i]);
    free(pMarket->customers);
    pMarket->customers = NULL;
    pMarket->customerCount = 0;
}

void freeMarket(SuperMarket* pMarket) {
    if (!pMarket) return;
    freeProducts(pMarket);
    freeCustomers(pMarket);
    free(pMarket->storeName);
    pMarket->storeName = NULL;
}
