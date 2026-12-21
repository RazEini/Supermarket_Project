#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "Shopping.h"
#include "Inventory.h"
#include "CustomerManagement.h"
#include "General.h"

static Customer* promptRegisteredCustomer(const SuperMarket* pMarket) {
    char id[MAX_ID_LENGTH];
    Customer* pCustomer;

    while (1) {
        if (!inputCustomerId(id)) {
            if (feof(stdin)) return NULL;
            printf("ID must contain exactly %d digits.\n", CUSTOMER_ID_LENGTH);
            continue;
        }
        pCustomer = findCustomerById(pMarket, id);
        if (pCustomer) return pCustomer;
        puts("No registered customer has that ID.");
    }
}

static int askYesNo(const char* prompt) {
    char answer[YES_NO_BUF_SIZE];

    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        if (!myGets(answer, sizeof(answer))) {
            if (feof(stdin)) return -1;
            puts("Answer with y or n.");
            continue;
        }
        if ((answer[0] == 'y' || answer[0] == 'Y') && !answer[1]) return 1;
        if ((answer[0] == 'n' || answer[0] == 'N') && !answer[1]) return 0;
        puts("Answer with y or n.");
    }
}

static int selectProduct(const SuperMarket* pMarket, Product** ppProduct) {
    char barcode[PRODUCT_BARCODE_SIZE];
    int status = inputProductBarcode(barcode);

    if (status <= 0) return status;
    *ppProduct = findProductByBarcode(pMarket, barcode);
    if (!*ppProduct) {
        puts("No product has that barcode.");
        return 0;
    }
    return 1;
}

static int readPurchaseQuantity(int stock, int* pAmount) {
    if (stock <= 0) {
        puts("This product is out of stock.");
        return 0;
    }
    while (1) {
        if (!readIntValue("Quantity to buy: ", pAmount)) {
            if (feof(stdin)) return -1;
            puts("Enter a whole number.");
            continue;
        }
        if (*pAmount > 0 && *pAmount <= stock) return 1;
        printf("Quantity must be between 1 and %d.\n", stock);
    }
}

static int ensureCustomerCart(Customer* pCustomer) {
    if (pCustomer->pCart) return 1;
    pCustomer->pCart = (ShoppingCart*)malloc(sizeof(*pCustomer->pCart));
    if (!pCustomer->pCart) return 0;
    initCart(pCustomer->pCart);
    return 1;
}

static int addSelectedProduct(SuperMarket* pMarket, Customer* pCustomer) {
    Product* pProduct;
    int amount;
    int status = selectProduct(pMarket, &pProduct);

    if (status <= 0) return status;
    status = readPurchaseQuantity(pProduct->stock, &amount);
    if (status <= 0) return status;
    if (!ensureCustomerCart(pCustomer) ||
        !addItemToCart(pCustomer->pCart, pProduct->barcode, pProduct->price, amount)) {
        return -1;
    }
    pProduct->stock -= amount;
    return 1;
}

static int shoppingLoop(SuperMarket* pMarket, Customer* pCustomer) {
    int answer = askYesNo("Do you want to buy a product? (y/n): ");

    while (answer == 1) {
        if (addSelectedProduct(pMarket, pCustomer) < 0) return 0;
        answer = askYesNo("Continue shopping? (y/n): ");
    }
    return answer == 0;
}

int startShopping(SuperMarket* pMarket) {
    Customer* pCustomer;

    if (!pMarket) return 0;
    if (!pMarket->customerCount) {
        puts("Register a customer first.");
        return 0;
    }
    if (!pMarket->productCount) {
        puts("Add products first.");
        return 0;
    }
    pCustomer = promptRegisteredCustomer(pMarket);
    if (!pCustomer) return 0;
    printAllProducts(pMarket);
    return shoppingLoop(pMarket, pCustomer);
}

static Customer* promptCustomerWithCart(const SuperMarket* pMarket) {
    Customer* pCustomer;

    if (!pMarket) return NULL;
    if (!pMarket->customerCount) {
        puts("There are no registered customers.");
        return NULL;
    }
    pCustomer = promptRegisteredCustomer(pMarket);
    if (!pCustomer) return NULL;
    if (!pCustomer->pCart || !pCustomer->pCart->distinctItems) {
        puts("This customer has no items in the cart.");
        return NULL;
    }
    return pCustomer;
}

int printCustomerCart(const SuperMarket* pMarket) {
    Customer* pCustomer = promptCustomerWithCart(pMarket);

    if (!pCustomer) return 0;
    puts("\n------------------ SHOPPING CART ----------------");
    printShoppingCart(pCustomer->pCart);
    puts("------------------------------------------------");
    return 1;
}

static int canRestoreCartStock(const SuperMarket* pMarket, const ShoppingCart* pCart) {
    for (int i = 0; i < pCart->distinctItems; i++) {
        Product* pProduct = findProductByBarcode(pMarket, pCart->items[i]->barcode);
        if (!pProduct || pProduct->stock > INT_MAX - pCart->items[i]->count) return 0;
    }
    return 1;
}

static void restoreCartStock(SuperMarket* pMarket, const ShoppingCart* pCart) {
    for (int i = 0; i < pCart->distinctItems; i++) {
        Product* pProduct = findProductByBarcode(pMarket, pCart->items[i]->barcode);
        pProduct->stock += pCart->items[i]->count;
    }
}

static int resolveCustomerCart(SuperMarket* pMarket, Customer* pCustomer) {
    int action;

    printShoppingCart(pCustomer->pCart);
    if (!getIntInRange("1-Pay, 2-Cancel purchase: ", 1, 2, &action)) return 0;
    if (action == 2) {
        if (!canRestoreCartStock(pMarket, pCustomer->pCart)) return 0;
        restoreCartStock(pMarket, pCustomer->pCart);
        puts("Purchase canceled; inventory restored.");
    }
    else {
        puts("Payment completed.");
    }
    freeShoppingCart(pCustomer->pCart);
    pCustomer->pCart = NULL;
    return 1;
}

int manageCustomerCart(SuperMarket* pMarket) {
    Customer* pCustomer = promptCustomerWithCart(pMarket);

    if (!pMarket) return 0;
    if (!pCustomer) return 0;
    return resolveCustomerCart(pMarket, pCustomer);
}

int resolvePendingCarts(SuperMarket* pMarket) {
    if (!pMarket) return 0;
    for (int i = 0; i < pMarket->customerCount; i++) {
        Customer* pCustomer = &pMarket->customers[i];
        if (pCustomer->pCart && pCustomer->pCart->distinctItems) {
            printf("Cart for %s\n", pCustomer->name);
            if (!resolveCustomerCart(pMarket, pCustomer)) return 0;
        }
    }
    return 1;
}
