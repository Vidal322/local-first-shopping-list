#include <iostream>
#include <vector>
#include <thread>
#include <string>
#include <random>
#include "databaseHandler.h"

#include "client.h"

int main() {
    const int numClients = 2; // Number of clients
    const std::vector<std::string> cartIDs = {
        "140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed3",
        "140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed4"
    };

    std::vector<Client> clients(numClients);
    std::vector<std::thread> threads;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, cartIDs.size() - 1);

    for (int i = 0; i < numClients; ++i) {
        threads.emplace_back([&clients, &cartIDs, i, &dist, &gen](){
            ShoppingCart cart;
            cart.setId(cartIDs[dist(gen)]);
            Item item1("Item 1");
            Item item2("Item 2");
            if(i % 2 == 0) {
                cart.setId("fffffffffffffffc3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed3");
                cart.addItem(&item1);
            }
            else {
                cart.addItem(&item2);
            }

            clients[i].setCurrentCart(cart);
            clients[i].put();
            clients[i].get(std::string("fffffffffffffffc3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed3"));
            clients[i].saveCurrentCartToLocal();
        });
    }

    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }

    return 0;
}
