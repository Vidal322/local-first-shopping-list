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
    Client client7(7);
    Client client8(8);
    Client client9(9);
    Client client10(10);
    Client client11(11);
    Client client12(12);
    Client client13(13);
    Client client14(14);
    Client client15(15);
    Client client16(16);
    Client client17(17);
    Client client18(18);
    Client client19(19);
    Client client20(20);
    Client client21(21);

    // Shopping carts
    ShoppingCart cart1;
    ShoppingCart cart2;
    ShoppingCart cart3;

    // Launch clients in separate threads
    std::thread clientThread1([&client1, cart1]() { client1.get(cart1.getId()); });
    std::thread clientThread2([&client2, cart2]() { client2.get(cart2.getId()); });
    std::thread clientThread3([&client3, cart3]() { client3.get(cart3.getId()); });
    std::thread clientThread4([&client4, cart1]() { client4.get(cart1.getId()); });
    std::thread clientThread5([&client5, cart2]() { client5.get(cart2.getId()); });
    std::thread clientThread6([&client6, cart3]() { client6.get(cart3.getId()); });
    std::thread clientThread7([&client7, cart1]() { client7.get(cart1.getId()); });
    std::thread clientThread8([&client8, cart2]() { client8.get(cart2.getId()); });
    std::thread clientThread9([&client9, cart3]() { client9.get(cart3.getId()); });
    std::thread clientThread10([&client10, cart1]() { client10.get(cart1.getId()); });
    std::thread clientThread11([&client11, cart2]() { client11.get(cart2.getId()); });
    std::thread clientThread12([&client12, cart3]() { client12.get(cart3.getId()); });
    std::thread clientThread13([&client13, cart1]() { client13.get(cart1.getId()); });
    std::thread clientThread14([&client14, cart2]() { client14.get(cart2.getId()); });
    std::thread clientThread15([&client15, cart3]() { client15.get(cart3.getId()); });
    std::thread clientThread16([&client16, cart1]() { client16.get(cart1.getId()); });
    std::thread clientThread17([&client17, cart2]() { client17.get(cart2.getId()); });
    std::thread clientThread18([&client18, cart3]() { client18.get(cart3.getId()); });
    std::thread clientThread19([&client19, cart1]() { client19.get(cart1.getId()); });
    std::thread clientThread20([&client20, cart2]() { client20.get(cart2.getId()); });
    std::thread clientThread21([&client21, cart3]() { client21.get(cart3.getId()); });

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
    clientThread11.join();
    clientThread12.join();
    clientThread13.join();
    clientThread14.join();
    clientThread15.join();
    clientThread16.join();
    clientThread17.join();
    clientThread18.join();
    clientThread19.join();
    clientThread20.join();
    clientThread21.join();

    return 0;
}
