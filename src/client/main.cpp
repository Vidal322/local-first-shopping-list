#include <iostream>
#include <vector>
#include <thread>
#include <string>
#include <random>

#include "client.h"

int main() {
    const int numClients = 100; // Number of clients
    const std::vector<std::string> cartIDs = {
        "140d80d76219db9a3ad5943fd518018ef24ad0ff5cd8f4f9606da4a0a051eed1",
        "246fb875a16dfef7e00ecd5dbe3424085c25bc75d4e809f7d9c517e6d4dbea14"
    };

    std::vector<Client> clients(numClients);
    std::vector<std::thread> threads;
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, cartIDs.size() - 1);

    for (int i = 0; i < numClients; ++i) {
        threads.emplace_back([&clients, &cartIDs, i, &dist, &gen]() {
            clients[i].get(cartIDs[dist(gen)]);
        });
    }

    // Wait for all threads to complete
    for (auto& thread : threads) {
        thread.join();
    }

    return 0;
}
