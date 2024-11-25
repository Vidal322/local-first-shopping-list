#include "client.h"
#include "../utils/databaseHandler.h"

using namespace std;

int main() {
    Client client;
    ShoppingCart cart;
    Item item1("Item 1");
    Item item2("Item 2");
    Item item3("Item 3");

    cart.addItem(&item1);
    cart.addItem(&item2);
    cart.addItem(&item3);
    client.synchronizeCart(cart.toString());
    cart.printItems();

    cart.removeItem(&item2);
    DatabaseHandler::saveLocally(cart);
    DatabaseHandler::loadLocally(cart.getId()).printItems();

    return 0;
}