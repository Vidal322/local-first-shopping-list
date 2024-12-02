#include "client.h"
#include "../utils/databaseHandler.h"

using namespace std;

int main() {
    Client client;
    ShoppingCart cart;
    Item item1("Item 1");
    Item item2("Item 2");
    Item item3("Item 3");
    std::string sha256 = Utils::sha256(cart.toString());
    cout << sha256 << endl;


    return 0;
}