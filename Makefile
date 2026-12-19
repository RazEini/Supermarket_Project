CC=gcc
OBJS=Customer.o Date.o General.o main.o Product.o ShoppingCart.o ShoppingItem.o Supermarket.o
EXEC=supermarket
DEBUG = -g
CFLAGS = -std=c99  -Wall -Werror $(DEBUG)

$(EXEC) : $(OBJS)
	$(CC) $(OBJS) -o $@


Customer.o: Customer.c Customer.h ShoppingCart.h ShoppingItem.h Product.h \
 Date.h General.h
Date.o: Date.c Date.h General.h
General.o: General.c General.h
main.o: main.c main.h General.h Supermarket.h Customer.h ShoppingCart.h \
 ShoppingItem.h Product.h Date.h
Product.o: Product.c Product.h Date.h General.h
ShoppingCart.o: ShoppingCart.c ShoppingCart.h ShoppingItem.h Product.h \
 Date.h General.h
ShoppingItem.o: ShoppingItem.c ShoppingItem.h Product.h Date.h
Supermarket.o: Supermarket.c Supermarket.h Customer.h ShoppingCart.h \
 ShoppingItem.h Product.h Date.h General.h main.h


clean: 
	rm -f $(EXEC) $(OBJS)
	
