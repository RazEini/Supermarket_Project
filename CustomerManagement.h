#pragma once
#include "Supermarket.h"

int addCustomer(SuperMarket* pMarket);
int customerIdExists(const SuperMarket* pMarket, const char* id);
Customer* findCustomerById(const SuperMarket* pMarket, const char* id);
void printAllCustomers(const SuperMarket* pMarket);
