#ifndef SHOPPING_CART
#define SHOPPING_CART

#include <iostream>
#include <fstream>
#include "item.cpp"
#include "crdt.cpp"


class ShoppingCart {

    public:
        ShoppingCart() {
            this->items = {};
        }

        std::string getId(){
            return id;
        }

        AddWinSet<Item*> getItems(){
            return items;
        }

        void addItem(Item* item) {
            this->items.add(item);
        }

        void removeItem(Item* item) {
            this->items.rmv(item);
        }

        void printItems() {
            std::cout << " Shopping Cart Items " << std::endl;
            items.display();
        }

        

    private:
        std::string id;          // Unique ID
        AddWinSet<Item*> items;  // CRDT set of items
};

#endif
