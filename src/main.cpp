#include "shoppingCart.cpp"
#include <iostream>

int main() {
    ShoppingCart cart;
    Item item1("Item 1");
    Item item2("Item 2");
    Item item3("Item 3");

    cart.addItem(&item1);
    cart.addItem(&item2);
    cart.addItem(&item3);

    cart.printItems();

    cart.removeItem(&item2);
    cart.addItem(&item2);

    cart.printItems();

    return 0;
}