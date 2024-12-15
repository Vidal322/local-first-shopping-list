#include <iostream>
#include "client.h"
#include "menu.h"

int main() {
    // Create a client
    Client client;

    // Create a menu
    Menu menu;

    // Run the menu for the client
    std::cout << "Welcome to the Shopping Cart System!\n";

    while (true) {
        if (menu.showMenu(client) == 0) {
            std::cout << "Exiting the Shopping Cart System. Goodbye!\n";
            break;
        }
    }

    return 0;
}
