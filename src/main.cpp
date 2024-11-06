#include "shoppingCart.cpp"
#include "databaseHandler.cpp"
#include <iostream>

int main(int argc, char const *argv[]) {
    ShoppingCart cart;
    Item item1("Item 1");
    Item item2("Item 2");
    Item item3("Item 3");

    cart.addItem(&item1);
    cart.addItem(&item2);
    cart.addItem(&item3);

    DatabaseHandler::saveLocally(cart);

    ShoppingCart loadedCart = DatabaseHandler::loadLocally(cart.getId());
    cart.addItem(&item1);
    loadedCart.printItems();
    cart.printItems();

    return 0;
}