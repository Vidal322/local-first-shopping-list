#include "client.h"
#include "../utils/databaseHandler.h"
#include "../shopping_cart/shoppingCart.h"
#include <thread>

using namespace std;

int main() {
    // Start clients
    Client client1{};
    Client client2{};
    /*
    Client client3{};
    Client client4{};
    Client client5{};
    Client client6{};
    Client client7{};
    Client client8{};
    Client client9{};
    Client client10{};
     */

    // Shopping carts
    ShoppingCart cart1;
    ShoppingCart cart2;
    ShoppingCart cart3;

    //DatabaseHandler::saveCartonServer(cart1, "aaaaa");

    // Launch clients in separate threads
    std::thread clientThread1([&client1, cart1]() { client1.put(cart1); });
    std::thread clientThread2([&client2, cart2]() { client2.put(cart2); });
    /*
    std::thread clientThread3([&client3, cart3]() { client3.get(cart3.getId()); });
    std::thread clientThread4([&client4, cart1]() { client4.get(cart1.getId()); });
    std::thread clientThread5([&client5, cart2]() { client5.get(cart2.getId()); });
    std::thread clientThread6([&client6, cart3]() { client6.get(cart3.getId()); });
    std::thread clientThread7([&client7, cart1]() { client7.get(cart1.getId()); });
    std::thread clientThread8([&client8, cart2]() { client8.get(cart2.getId()); });
    std::thread clientThread9([&client9, cart3]() { client9.get(cart3.getId()); });
    std::thread clientThread10([&client10, cart1]() { client10.get(cart1.getId()); });
    */

    // Wait for all threads to complete
    clientThread1.join();
    clientThread2.join();
    /*
    clientThread3.join();
    clientThread4.join();
    clientThread5.join();
    clientThread6.join();
    clientThread7.join();
    clientThread8.join();
    clientThread9.join();
    clientThread10.join();
     */

    return 0;
}
