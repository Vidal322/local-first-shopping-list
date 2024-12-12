#include "menu.h"

#include "menu.h"

Menu::Menu() = default;

int Menu::showMenu(Client& client) {
    int option;
    std::string id;
    cout << "1. Load Cart from local database\n";
    cout << "2. Get Cart from server\n";
    cout << "3. Add item to cart\n";
    cout << "4. Remove item from cart\n";
    cout << "5. Save cart to server\n";
    cout << "6. Exit\n";
    cout << "Choose an option: ";
    cin >> option;
    switch (option) {
        case 1:
            cout << "Enter cart ID: ";
            cin >> id;
            client.loadCartFromLocal(id);
            break;
        case 2:
            cout << "Enter cart ID: ";
            cin >> id;
            client.get(id);
            break;
        case 3:
            //client.addItem();
            break;
        case 4:
            //client.removeItem();
            break;
        case 5:
            //client.saveCart();
            break;
        case 6:
            return 0;
        default:
            cout << "Invalid option\n";
    }
    return 0;
}



