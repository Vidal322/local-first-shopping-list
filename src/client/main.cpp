#include "client.h"
#include "../utils/databaseHandler.h"
#include "../shopping_cart/shoppingCart.h"
#include <thread>

using namespace std;

int main() {
    // Start clients
    Client client1(1);
    Client client2(2);
    Client client3(3);
    Client client4(4);
    Client client5(5);
    Client client6(6);
    ShoppingCart cart;
    ShoppingCart cart2;
    ShoppingCart cart3;
    Item item1("Item 1");
    Item item2("Item 2");
    Item item3("Item 3");

    // Launch clients in separate threads
    std::thread clientThread1([&client1, cart]() { client1.get(cart.getId()); });
    std::thread clientThread2([&client2, cart2]() { client2.get(cart2.getId()); });
    std::thread clientThread3([&client3, cart3]() { client3.get(cart3.getId()); });
    std::thread clientThread4([&client4, cart]() { client4.get(cart.getId()); });
    std::thread clientThread5([&client5, cart2]() { client5.get(cart2.getId()); });
    std::thread clientThread6([&client6, cart3]() { client6.get(cart3.getId()); });

    // Wait for all threads to complete
    clientThread1.join();
    clientThread2.join();
    clientThread3.join();
    clientThread4.join();
    clientThread5.join();
    clientThread6.join();

    return 0;
}