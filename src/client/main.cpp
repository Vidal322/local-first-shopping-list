#include "client.h"
#include "../utils/databaseHandler.h"
#include "../shopping_cart/shoppingCart.h"
#include <thread>

using namespace std;

int main() {
    // Start clients
    Client client1{};
    Client client2{};
    Client client3{};
    Client client4{};
    Client client5{};
    Client client6{};
    Client client7{};
    Client client8{};
    Client client9{};
    Client client10{};

    // Launch clients in separate threads
    std::thread clientThread1([&client1]() { client1.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });
    std::thread clientThread2([&client2]() { client2.get(std::string("246fb875a16dfef7e00ecd5dbe3424085c25bc75d4e809f7d9c517e6d4dbea14")); });
    std::thread clientThread3([&client3]() { client3.get(std::string("246fb875a16dfef7e00ecd5dbe3424085c25bc75d4e809f7d9c517e6d4dbea14")); });
    std::thread clientThread4([&client4]() { client4.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });
    std::thread clientThread5([&client5]() { client5.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });
    std::thread clientThread6([&client6]() { client6.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });
    std::thread clientThread7([&client7]() { client7.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });
    std::thread clientThread8([&client8]() { client8.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });
    std::thread clientThread9([&client9]() { client9.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });
    std::thread clientThread10([&client10]() { client10.get(std::string("140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1")); });

    // Wait for all threads to complete
    clientThread1.join();
    clientThread2.join();
    clientThread3.join();
    clientThread4.join();
    clientThread5.join();
    clientThread6.join();
    clientThread7.join();
    clientThread8.join();
    clientThread9.join();
    clientThread10.join();

    return 0;
}
