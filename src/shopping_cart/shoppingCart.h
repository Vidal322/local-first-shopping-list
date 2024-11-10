#ifndef SHOPPING_CART_H
#define SHOPPING_CART_H

#include <iostream>
#include <fstream>
#include <chrono>
#include <random>
#include <sstream>
#include <string>
#include "../crdt/crdt.h"
#include "item.h"              

class ShoppingCart {
public:

    // Constructors
    ShoppingCart();
    ShoppingCart(AddWinSet<Item*>&& items);
    ShoppingCart(std::string id, AddWinSet<Item*> items);

    // Getters
    std::string getId() const;
    AddWinSet<Item*> getItems() const;

    // Modifiers
    void merge(const AddWinSet<Item*>& other); 
    void addItem(Item*&& item);
    void removeItem(Item* item);
    void setItems(AddWinSet<Item*> items);

    // Display
    void printItems() const;

private:
    std::string id;          // Unique ID
    AddWinSet<Item*> items;  // CRDT set of items

    // Generates a unique ID for the shopping cart
    std::string generateUniqueId();
};

#endif // SHOPPING_CART_H
