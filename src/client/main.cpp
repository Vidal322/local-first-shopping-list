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
    cout << cart.toString() << endl;
    cout << Utils::hex_str_to_bin_str(Utils::sha256(cart.getId())) << endl;

    return 0;
}