#ifndef SHOPPING_CART
#define SHOPPING_CART

#include <iostream>
#include <fstream>
#include <chrono>
#include <random>
#include <sstream>
#include "item.cpp"
#include "crdt.cpp"


class ShoppingCart {

    public:
        ShoppingCart() {
            this->id = generateUniqueId();
            this->items = {};
        }

        ShoppingCart(std::string id, AddWinSet<Item*> items) {
            this->id = id;
            this->items = items;
        }

        std::string getId(){
            return id;
        }

        AddWinSet<Item*> getItems(){
            return items;
        }

        void addItem(Item* item) {
            this->items.addElement(item);
        }

        void removeItem(Item* item) {
            this->items.rmv(item);
        }

        void setItems(AddWinSet<Item*> items){
            this->items = items;
        }

        void printItems() {
            std::cout << " Shopping Cart Items " << std::endl;
            items.display();
        }

        

    private:
        std::string id;          // Unique ID
        AddWinSet<Item*> items;  // CRDT set of items

        std::string generateUniqueId() {
            auto now = std::chrono::system_clock::now();
            auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
            
            std::random_device rd;
            std::mt19937 generator(rd());
            std::uniform_int_distribution<int> distribution(0, 99999);
            int random_value = distribution(generator);
            
            std::stringstream ss;
            ss << now_ms << "_" << random_value;
            return ss.str();
        }
};

#endif
