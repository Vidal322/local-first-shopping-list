#ifndef SHOPPING_CART
#define SHOPPING_CART

#include <iostream>
#include "item.cpp"
#include "crdt.cpp"


class ShoppingCart {

    public:
        // Default constructor
        ShoppingCart() {
            this->items = {};
        }

        // Constructor with a set of items
        ShoppingCart(AddWinSet<Item*>&& items) {
            this->items = std::move(items);
        }


        void setItems(AddWinSet<Item*> items) {
            this->items = items;
        }

        AddWinSet<Item*> getItems() {
            return this->items;
        }

        void merge(const AddWinSet<Item*>& other) { // TODO: merge should be with a ShoppingCart? Or is it ok like this?
            this->items.merge(other);
        }

        // void addItem(Item* item) {
        //     this->items.add(item);
        // }

        void addItem(Item*&& item) {
            items.add(std::move(item));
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
