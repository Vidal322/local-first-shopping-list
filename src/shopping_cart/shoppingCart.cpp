#ifndef SHOPPING_CART
#define SHOPPING_CART

#include "shoppingCart.h"


class ShoppingCart {

    public:
        // Default constructor
        ShoppingCart() {
            this->id = generateUniqueId();
            this->items = AddWinSet<Item*>();
        }
        
        ShoppingCart(AddWinSet<Item*>&& items) {
            this->items = std::move(items);
        }
        
        //Constructor with the id and the set of items (used for loading from the database)
        ShoppingCart(std::string id, AddWinSet<Item*> items) {
            this->id = id;
            this->items = items;
        }

        std::string getId() const {
            return id;
        }

        AddWinSet<Item*> getItems() const {
            return items;
        }

        void merge(const AddWinSet<Item*>& other) { // TODO: merge should be with a ShoppingCart? Or is it ok like this?
            this->items.merge(other);
        }

        void addItem(Item*&& item) {
            items.addElement(std::move(item));
        }

        void removeItem(Item* item) {
            this->items.rmv(item);
        }

        void setItems(AddWinSet<Item*> items){
            this->items = items;
        }

        void printItems() const {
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
