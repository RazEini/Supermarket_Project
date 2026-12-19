#pragma once
#include "ShoppingCart.h"

#define CUSTOMER_ID_LENGTH 9
#define MAX_ID_LENGTH (CUSTOMER_ID_LENGTH + 1)

typedef struct
{
    char id[MAX_ID_LENGTH];
    char* name;
    ShoppingCart* pCart;

}Customer;

void initCustomer(Customer* pCustomer);
int inputCustomerId(char* id);
int inputCustomerName(Customer* pCustomer);
void printCustomer(const Customer* pCustomer);
void freeCustomer(Customer* pCust);



