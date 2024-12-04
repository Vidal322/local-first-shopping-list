#include "client.h"
#include "../utils/databaseHandler.h"
#include <thread>

using namespace std;

int main() {
    // Start clients
    Client client1(1);
    /*
    Client client2(2);
    Client client3(3);
    Client client4(4);
    Client client5(5);
    Client client6(6);
    */

    // Launch clients in separate threads
    //std::thread clientThread1([&client1]() { client1.get(client1.getCardId()); });
    std::thread clientThread1([&client1]() { client1.put(client1.getCart()); });
    /*
    std::thread clientThread2([&client2]() { client2.get(client2.getCardId()); });
    std::thread clientThread3([&client3]() { client3.get(client3.getCardId()); });
    std::thread clientThread4([&client4]() { client4.get(client4.getCardId()); });
    std::thread clientThread5([&client5]() { client5.get(client5.getCardId()); });
    std::thread clientThread6([&client6]() { client6.get(client6.getCardId()); });
    */

    // Wait for all threads to complete
    clientThread1.join();
    /*
    clientThread2.join();
    clientThread3.join();
    clientThread4.join();
    clientThread5.join();
    clientThread6.join();
    */

    return 0;
}