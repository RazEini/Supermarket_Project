#include <stdio.h>
#include <stdlib.h>
#include "Supermarket.h"

int main(void) {
    SuperMarket market;

    if (!initSuperMarket(&market)) {
        puts("Could not initialize the supermarket.");
        freeMarket(&market);
        return EXIT_FAILURE;
    }
    
    if (!runSuperMarket(&market)) {
        puts("Could not complete the supermarket session.");
        freeMarket(&market);
        return EXIT_FAILURE;
    }

    freeMarket(&market);
    return EXIT_SUCCESS;
}
