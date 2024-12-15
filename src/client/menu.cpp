#include "menu.h"
#include <iostream>

Menu::Menu() = default;

int Menu::showMenu(Client& client) {
    int option;
    std::string id;
    while (true) {
        // Print the menu options with some spacing for readability
        cout << "\n--------------------------------------------\n";
        cout << "               MENU OPTIONS                 \n";
        cout << "--------------------------------------------\n";
        cout << "1. Load Cart from local database\n";
        cout << "2. Get Cart from server\n";
        cout << "3. Add item to cart\n";
        cout << "4. Remove item from cart\n";
        cout << "5. Save cart to server\n";
        cout << "6. Create a new cart\n";
        cout << "7. List items in the current cart\n";
        cout << "8. Login\n";
        cout << "9. Exit\n";
        cout << "--------------------------------------------\n";
        cout << "Choose an option: ";
        cin >> option;

        // Perform the selected action based on user input
        switch (option) {
            case 1:
                cout << "\nEnter cart ID: ";
                cin >> id;
                client.loadCartFromLocal(id);
                break;
            case 2:
                cout << "\nEnter cart ID: ";
                cin >> id;
                client.get(id);
                break;
            case 3: {
                std::string itemName;

                cout << "\nEnter item name: ";
                cin.ignore();
                std::getline(cin, itemName);

                Item* item = new Item(itemName);
                client.addItem(item);
                cout << "\nItem added to cart.\n";
                break;
            }
            case 4: {
                std::string itemName;

                cout << "\nEnter item name to remove: ";
                cin.ignore();
                std::getline(cin, itemName);

                const auto item = new Item(itemName);
                client.removeItem(item);
                cout << "\nItem removed from cart.\n";
                break;
            }
            case 5:
                client.put();
                cout << "\nCart saved to server.\n";
                break;
            case 6: {
                ShoppingCart newCart;
                cout << "\nCreating a new cart...\n";
                client.setCurrentCart(newCart);
                cout << "\nNew cart created with ID: " << newCart.getId() << "\n";
                break;
            }
            case 7: {
                cout << "Cart ID:" << client.getCurrentCart().getId() << std::endl;
                cout << "\nCurrent cart items:\n";
                client.getCurrentCart().printItems();
                break;
            }
            case 8: {
                cout << "\nEnter client ID: ";
                cin >> id;
                client.setID(id);
                break;
            }
            case 9:
                return 0;
            default:
                cout << "\nInvalid option. Please try again.\n";
        }

        // Wait for user to press Enter before showing the menu again
        cout << "\nPress Enter to continue...";
        cin.ignore(); // To clear any extra input from previous operations
        cin.get();    // Waits for Enter key
    }
}
