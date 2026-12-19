#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <time.h>
#include "Supermarket.h"
#include "General.h"
#include "main.h"

static int chooseValue(const char* prompt, int minimum, int maximum, int* value) {
    while (1) {
        if (!readIntValue(prompt, value)) {
            if (feof(stdin)) return 0;
            puts("Invalid input. Try again.");
            continue;
        }
        if (*value >= minimum && *value <= maximum) return 1;
        printf("Enter a value between %d and %d.\n", minimum, maximum);
    }
}

static int readBarcode(char* barcode) {
    char input[MAX_STR_LEN];

    while (1) {
        printf("Enter product barcode: ");
        fflush(stdout);
        if (!myGets(input, sizeof(input))) {
            if (feof(stdin)) return 0;
            puts("Barcode is too long. Try again.");
            continue;
        }
        if (!isValidProductBarcode(input)) {
            puts("Invalid barcode. Use a valid 7-character barcode.");
            continue;
        }
        strcpy(barcode, input);
        return 1;
    }
}

Product* getProductFromUser(SuperMarket* pMarket, const char* barcode) {
    if (!pMarket || !barcode) return NULL;
    for (int i = 0; i < pMarket->productCount; i++) {
        if (strcmp(pMarket->products[i]->barcode, barcode) == 0) {
            return pMarket->products[i];
        }
    }
    return NULL;
}

static int generateUniqueBarcode(SuperMarket* pMarket, ProductType type, char* barcode) {
    const char* prefix = getProductTypePrefix(type);
    int start = rand() % 90000;

    for (int i = 0; i < 90000; i++) {
        int number = 10000 + (start + i) % 90000;
        snprintf(barcode, PRODUCT_BARCODE_SIZE, "%s%05d", prefix, number);
        if (!getProductFromUser(pMarket, barcode)) return 1;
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
    if (!chooseValue("Product type: ", 1, eNofProducts, &choice)) return 0;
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

    if (!readBarcode(barcode)) return 0;
    pProduct = getProductFromUser(pMarket, barcode);
    if (!pProduct) {
        puts("No product has that barcode.");
        return 0;
    }
    available = INT_MAX - pProduct->stock;
    if (available < 1) {
        puts("The stock count cannot be increased further.");
        return 0;
    }
    if (!chooseValue("Quantity to add: ", 1, available, &amount)) return 0;
    pProduct->stock += amount;
    return 1;
}

int addProduct(SuperMarket* pMarket) {
    int choice;

    if (!pMarket) return 0;
    if (!pMarket->productCount) return createNewProduct(pMarket);
    if (!chooseValue("1-New product, 2-Restock existing product: ", 1, 2, &choice)) return 0;
    return choice == 1 ? createNewProduct(pMarket) : addStockToProduct(pMarket);
}

int customerIdExists(const SuperMarket* pMarket, const char* id) {
    if (!pMarket || !id) return 0;
    for (int i = 0; i < pMarket->customerCount; i++) {
        if (strcmp(pMarket->customers[i].id, id) == 0) return 1;
    }
    return 0;
}

static int readUniqueCustomerId(SuperMarket* pMarket, char* id) {
    while (1) {
        if (!inputCustomerId(id)) {
            if (feof(stdin)) return 0;
            puts("ID must contain exactly 9 digits.");
            continue;
        }
        if (!customerIdExists(pMarket, id)) return 1;
        puts("That ID is already registered. Enter only a new ID.");
    }
}

static int appendCustomer(SuperMarket* pMarket, Customer* pCustomer) {
    Customer* customers = (Customer*)realloc(
        pMarket->customers, (pMarket->customerCount + 1) * sizeof(*customers));

    if (!customers) return 0;
    pMarket->customers = customers;
    pMarket->customers[pMarket->customerCount++] = *pCustomer;
    pCustomer->name = NULL;
    return 1;
}

int addCustomer(SuperMarket* pMarket) {
    Customer customer;

    if (!pMarket) return 0;
    initCustomer(&customer);
    if (!readUniqueCustomerId(pMarket, customer.id) ||
        !inputCustomerName(&customer) || !appendCustomer(pMarket, &customer)) {
        freeCustomer(&customer);
        return 0;
    }
    return 1;
}

void printSuperMarket(const SuperMarket* pMarket) {
    if (!pMarket) return;
    puts("\n==================== STORE ====================");
    printf("Store: %s\nCustomers: %d\nProducts: %d\n",
        pMarket->storeName, pMarket->customerCount, pMarket->productCount);
    puts("------------------------------------------------");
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

void printAllCustomers(const SuperMarket* pMarket) {
    if (!pMarket) return;
    if (!pMarket->customerCount) {
        puts("No registered customers.");
        return;
    }
    puts("\n------------------ CUSTOMERS -----------------");
    for (int i = 0; i < pMarket->customerCount; i++) {
        printCustomer(&pMarket->customers[i]);
        puts("------------------------------------------------");
    }
}

static Customer* findCustomerById(SuperMarket* pMarket, const char* id) {
    for (int i = 0; i < pMarket->customerCount; i++) {
        if (strcmp(pMarket->customers[i].id, id) == 0) {
            return &pMarket->customers[i];
        }
    }
    return NULL;
}

static Customer* promptRegisteredCustomer(SuperMarket* pMarket) {
    char id[MAX_ID_LENGTH];

    while (1) {
        if (!inputCustomerId(id)) {
            if (feof(stdin)) return NULL;
            puts("ID must contain exactly 9 digits.");
            continue;
        }
        Customer* pCustomer = findCustomerById(pMarket, id);
        if (pCustomer) return pCustomer;
        puts("No registered customer has that ID.");
    }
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
    if (!chooseValue("Option: ", 1, eExit, pOption)) {
        if (feof(stdin)) {
            *pOption = eExit;
            return 1;
        }
        return 0;
    }
    return 1;
}

int printProductByType(SuperMarket* pMarket) {
    ProductType type;

    if (!pMarket || !readProductType(&type)) return 0;
    puts("\n---------------- PRODUCTS BY TYPE -------------");
    for (int i = 0; i < pMarket->productCount; i++) {
        if (pMarket->products[i]->type == type) printProduct(pMarket->products[i]);
    }
    return 1;
}

static Product* selectProductForShopping(SuperMarket* pMarket) {
    char barcode[PRODUCT_BARCODE_SIZE];
    Product* pProduct;

    while (1) {
        if (!readBarcode(barcode)) return NULL;
        pProduct = getProductFromUser(pMarket, barcode);
        if (pProduct) return pProduct;
        puts("No product has that barcode.");
    }
}

static int readPurchaseQuantity(int stock, int* pAmount) {
    while (stock > 0) {
        if (!readIntValue("Quantity to buy: ", pAmount)) {
            if (feof(stdin)) return 0;
            puts("Enter a whole number.");
            continue;
        }
        if (*pAmount > 0 && *pAmount <= stock) return 1;
        printf("Quantity must be between 1 and %d.\n", stock);
    }
    puts("This product is out of stock.");
    return 0;
}

static int ensureCustomerCart(Customer* pCustomer) {
    if (pCustomer->pCart) return 1;
    pCustomer->pCart = (ShoppingCart*)malloc(sizeof(*pCustomer->pCart));
    if (!pCustomer->pCart) return 0;
    initCart(pCustomer->pCart);
    return 1;
}

static int addSelectedProduct(SuperMarket* pMarket, Customer* pCustomer) {
    Product* pProduct = selectProductForShopping(pMarket);
    int amount;

    if (!pProduct || !readPurchaseQuantity(pProduct->stock, &amount)) return 0;
    if (!ensureCustomerCart(pCustomer)) return 0;
    if (!addItemToCart(pCustomer->pCart, pProduct->barcode, pProduct->price, amount)) {
        return 0;
    }
    pProduct->stock -= amount;
    return 1;
}

static int askContinueShopping(void) {
    char answer[16];

    while (1) {
        printf("Continue shopping? (y/n): ");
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

static int startShopping(SuperMarket* pMarket) {
    Customer* pCustomer;
    int answer;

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
    while (1) {
        if (!addSelectedProduct(pMarket, pCustomer)) return 0;
        answer = askContinueShopping();
        if (answer <= 0) return answer == 0;
    }
}

static int printCustomerCart(SuperMarket* pMarket) {
    Customer* pCustomer;

    if (!pMarket->customerCount) {
        puts("There are no registered customers.");
        return 0;
    }
    pCustomer = promptRegisteredCustomer(pMarket);
    if (!pCustomer) return 0;
    if (!pCustomer->pCart || !pCustomer->pCart->distinctItems) {
        puts("This customer has no items in the cart.");
        return 0;
    }
    puts("\n------------------ SHOPPING CART ----------------");
    printShoppingCart(pCustomer->pCart);
    puts("------------------------------------------------");
    return 1;
}

static int canRestoreCartStock(SuperMarket* pMarket, const ShoppingCart* pCart) {
    for (int i = 0; i < pCart->distinctItems; i++) {
        Product* pProduct = getProductFromUser(pMarket, pCart->items[i]->barcode);
        if (!pProduct || pProduct->stock > INT_MAX - pCart->items[i]->count) return 0;
    }
    return 1;
}

static void restoreCartStock(SuperMarket* pMarket, const ShoppingCart* pCart) {
    for (int i = 0; i < pCart->distinctItems; i++) {
        Product* pProduct = getProductFromUser(pMarket, pCart->items[i]->barcode);
        pProduct->stock += pCart->items[i]->count;
    }
}

static int resolveCustomerCart(SuperMarket* pMarket, Customer* pCustomer) {
    int action;

    printShoppingCart(pCustomer->pCart);
    if (!chooseValue("1-Pay, 2-Cancel purchase: ", 1, 2, &action)) return 0;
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

static int manageCustomerCart(SuperMarket* pMarket) {
    Customer* pCustomer;

    if (!pMarket->customerCount) {
        puts("There are no registered customers.");
        return 0;
    }
    pCustomer = promptRegisteredCustomer(pMarket);
    if (!pCustomer) return 0;
    if (!pCustomer->pCart || !pCustomer->pCart->distinctItems) {
        puts("This customer has no items in the cart.");
        return 0;
    }
    return resolveCustomerCart(pMarket, pCustomer);
}

static int resolvePendingCarts(SuperMarket* pMarket) {
    for (int i = 0; i < pMarket->customerCount; i++) {
        Customer* pCustomer = &pMarket->customers[i];
        if (pCustomer->pCart && pCustomer->pCart->distinctItems) {
            printf("Cart for %s\n", pCustomer->name);
            if (!resolveCustomerCart(pMarket, pCustomer)) return 0;
        }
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
