#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CustomerManagement.h"
#include "General.h"

Customer* findCustomerById(const SuperMarket* pMarket, const char* id) {
    if (!pMarket || !id) return NULL;
    for (int i = 0; i < pMarket->customerCount; i++) {
        if (strcmp(pMarket->customers[i].id, id) == 0) {
            return &pMarket->customers[i];
        }
    }
    return NULL;
}

int customerIdExists(const SuperMarket* pMarket, const char* id) {
    return findCustomerById(pMarket, id) != NULL;
}

static int readUniqueCustomerId(SuperMarket* pMarket, char* id) {
    while (1) {
        if (!inputCustomerId(id)) {
            if (feof(stdin)) return 0;
            printf("ID must contain exactly %d digits.\n", CUSTOMER_ID_LENGTH);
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
