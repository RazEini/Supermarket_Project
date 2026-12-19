#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "Product.h"
#include "General.h"

static const char* productTypeStr[eNofProducts] = {
    "Shelf", "Frozen", "Fridge", "Fruit/Vegetable"
};
static const char* productTypePrefixes[eNofProducts] = { "SH", "FZ", "FR", "FV" };

const char* getProductTypePrefix(ProductType type) {
    if (type < 0 || type >= eNofProducts) return NULL;
    return productTypePrefixes[type];
}

int isValidProductBarcode(const char* barcode) {
    if (!barcode || strlen(barcode) != PRODUCT_BARCODE_LENGTH) return 0;
    if (!(barcode[0] == 'S' && barcode[1] == 'H') &&
        !(barcode[0] == 'F' && (barcode[1] == 'Z' ||
          barcode[1] == 'R' || barcode[1] == 'V'))) return 0;
    if (barcode[2] < '1' || barcode[2] > '9') return 0;
    for (int i = 3; i < PRODUCT_BARCODE_LENGTH; i++) {
        if (barcode[i] < '0' || barcode[i] > '9') return 0;
    }
    return 1;
}

/* Returns 1 for a valid barcode, 0 for an invalid one (message printed), -1 on end of input. */
int inputProductBarcode(char* barcode) {
    char input[MAX_STR_LEN];

    printf("Enter product barcode: ");
    fflush(stdout);
    if (!myGets(input, sizeof(input))) {
        if (feof(stdin)) return -1;
        puts("Barcode is too long.");
        return 0;
    }
    if (!isValidProductBarcode(input)) {
        puts("Invalid barcode. Use a valid 7-character barcode.");
        return 0;
    }
    strcpy(barcode, input);
    return 1;
}

static int inputProductName(Product* pProduct) {
    char name[MAX_STR_LEN];

    while (1) {
        printf("Enter product name (up to 20 characters): ");
        fflush(stdout);
        if (!myGets(name, sizeof(name))) {
            if (feof(stdin)) return 0;
            puts("Product name is too long. Try again.");
            continue;
        }
        if (strlen(name) > MAX_PRODUCT_NAME_LENGTH) {
            puts("Product name is too long. Try again.");
            continue;
        }
        if (name[0] == '\0') {
            puts("Product name cannot be empty.");
            continue;
        }
        strcpy(pProduct->name, name);
        return 1;
    }
}

static int inputProductPrice(Product* pProduct) {
    while (1) {
        if (!readFloatValue("Enter product price: ", &pProduct->price)) {
            if (feof(stdin)) return 0;
            puts("Enter a valid price.");
            continue;
        }
        if (pProduct->price > 0) {
            return 1;
        }
        puts("Price must be greater than zero.");
    }
}

static int inputProductStock(Product* pProduct) {
    while (1) {
        if (!readIntValue("Enter product stock: ", &pProduct->stock)) {
            if (feof(stdin)) return 0;
            puts("Enter a whole number for the stock.");
            continue;
        }
        if (pProduct->stock >= 0) {
            return 1;
        }
        puts("Stock cannot be negative.");
    }
}

void initProduct(Product* pProduct) {
    if (!pProduct) {
        return;
    }

    pProduct->name[0] = '\0';
    pProduct->barcode[0] = '\0';
    pProduct->type = eNofProducts;
    pProduct->price = 0.0f;
    pProduct->stock = 0;
    initDate(&pProduct->expirationDate);
}

int inputProductDetails(Product* pProduct, ProductType type, const char* barcode) {
    const char* prefix;

    if (!pProduct || type < 0 || type >= eNofProducts ||
        !isValidProductBarcode(barcode)) {
        return 0;
    }
    prefix = getProductTypePrefix(type);
    if (strncmp(barcode, prefix, 2) != 0) {
        return 0;
    }
    initProduct(pProduct);
    pProduct->type = type;
    strcpy(pProduct->barcode, barcode);
    if (!inputProductName(pProduct) || !inputProductPrice(pProduct) ||
        !inputProductStock(pProduct)) {
        return 0;
    }
    return inputDate(&pProduct->expirationDate, "Enter expiration date (DDMMYYYY): ");
}

void printProduct(const Product* pProduct) {
    if (!pProduct) {
        return;
    }

    printf("Product Name: %s\n", pProduct->name);
    printf("Barcode: %s\n", pProduct->barcode);
    if (pProduct->type >= 0 && pProduct->type < eNofProducts) {
        printf("Type: %s\n", productTypeStr[pProduct->type]);
    }
    else {
        printf("Type: unknown\n");
    }
    printf("Price: %.2f\n", pProduct->price);
    printf("Stock: %d\n", pProduct->stock);
    printf("Expiration Date: ");
    printDate(&pProduct->expirationDate);
}

void freeProduct(Product* pProduct) {
    if (!pProduct) {
        return;
    }
    free(pProduct);
}