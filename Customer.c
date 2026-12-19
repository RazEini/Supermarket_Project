#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Customer.h"
#include "General.h"

void initCustomer(Customer* pCustomer) {
    if (!pCustomer) {
        return;
    }
    pCustomer->id[0] = '\0';
    pCustomer->name = NULL;
    pCustomer->pCart = NULL;
}

int inputCustomerId(char* id) {
    char input[MAX_STR_LEN];

    if (!id) {
        return 0;
    }
    printf("Enter customer ID (%d digits): ", CUSTOMER_ID_LENGTH);
    fflush(stdout);
    if (!myGets(input, sizeof(input)) || strlen(input) != CUSTOMER_ID_LENGTH) {
        return 0;
    }
    for (int i = 0; i < CUSTOMER_ID_LENGTH; i++) {
        if (!isdigit((unsigned char)input[i])) {
            return 0;
        }
    }
    strcpy(id, input);
    return 1;
}

static int isEnglishLetter(unsigned char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static int appendNameLetter(char* output, size_t* length, size_t capacity, unsigned char ch) {
    if (*length + 1 >= capacity) return 0;
    output[*length] = *length == 0 ? (char)toupper(ch) : (char)tolower(ch);
    (*length)++;
    return 1;
}

static int appendNameSpace(char* output, size_t* length, size_t capacity) {
    if (*length + 1 >= capacity) return 0;
    output[(*length)++] = ' ';
    return 1;
}

static int normalizeNamePart(const char* source, char* destination, size_t capacity) {
    size_t outputLength = 0;
    int pendingSpace = 0;

    for (size_t i = 0; source[i]; i++) {
        unsigned char ch = (unsigned char)source[i];
        if (isEnglishLetter(ch)) {
            if (pendingSpace && outputLength &&
                !appendNameSpace(destination, &outputLength, capacity)) return 0;
            if (!appendNameLetter(destination, &outputLength, capacity, ch)) return 0;
            pendingSpace = 0;
        }
        else if (ch == ' ' && outputLength) {
            pendingSpace = 1;
        }
        else if (ch != ' ') {
            return 0;
        }
    }
    if (!outputLength) return 0;
    destination[outputLength] = '\0';
    return 1;
}

static int readNormalizedNamePart(const char* prompt, char* normalized, size_t size) {
    char input[MAX_STR_LEN];

    while (1) {
        printf("%s", prompt);
        fflush(stdout);
        if (!myGets(input, sizeof(input))) {
            if (feof(stdin)) return 0;
            puts("Name is too long. Try again.");
            continue;
        }
        if (normalizeNamePart(input, normalized, size)) return 1;
        puts("Use English letters and spaces only; the name cannot be empty.");
    }
}

int inputCustomerName(Customer* pCustomer) {
    char first[MAX_STR_LEN];
    char last[MAX_STR_LEN];
    size_t size;

    if (!pCustomer) return 0;
    if (!readNormalizedNamePart("Enter first name: ", first, sizeof(first)) ||
        !readNormalizedNamePart("Enter last name: ", last, sizeof(last))) return 0;
    size = strlen(first) + strlen(last) + NAME_JOIN_EXTRA;
    pCustomer->name = (char*)malloc(size);
    if (!pCustomer->name) return 0;
    snprintf(pCustomer->name, size, "%s - %s", first, last);
    return 1;
}

void printCustomer(const Customer* pCustomer) {
    if (!pCustomer) return;
    printf("Customer ID: %s\n", pCustomer->id);
    printf("Customer Name: %s\n", pCustomer->name ? pCustomer->name : "not set");
    if (pCustomer->pCart) printShoppingCart(pCustomer->pCart);
}

void freeCustomer(Customer* pCustomer) {
    if (!pCustomer) return;
    free(pCustomer->name);
    pCustomer->name = NULL;
    freeShoppingCart(pCustomer->pCart);
    pCustomer->pCart = NULL;
    pCustomer->id[0] = '\0';
}
