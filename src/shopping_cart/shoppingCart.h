#ifndef SHOPPING_CART_H
#define SHOPPING_CART_H

#include <iostream>
#include <fstream>
#include <chrono>
#include <random>
#include <sstream>
#include <string>
#include "../crdt/crdt.h"
#include "../utils/utils.h"
#include "item.h"          

class Utils;
class ShoppingCart {
  public:
    // Constructors
    ShoppingCart();                                                // Default constructor
    explicit ShoppingCart(AddWinSet<Item*>&& items);                         // Constructor with an rvalue set of items
    ShoppingCart(std::string&& id, const AddWinSet<Item*>& items);           // Constructor with id and set of items (for loading from DB)

    // Getters
    std::string getId() const;                                      // Getter for the unique ID
    AddWinSet<Item*> getItems() const;                              // Get items from the cart
    void setId(const std::string& id);                              // Setter for the shopping cart ID (use for test purposes only)

    // Modifiers
    void merge(const AddWinSet<Item*>& other);                      // Merge another ShoppingCart's items into this one
    void addItem(Item*&& item);                                     // Add an item to the cart (with rvalue reference)
    void removeItem(Item* item);                                    // Remove an item from the cart
    void setItems(const AddWinSet<Item*>& items);                           // Set the items (useful for loading from DB)

    // Display
    void printItems() const;                                        // Print the items in the cart
    std::string toString() const;                                   // Convert the shopping cart to a string

    bool operator==(const ShoppingCart& other) const;


  private:
    std::string id;          // Unique ID for the shopping cart
    AddWinSet<Item*> items;  // CRDT set of items// Generates a unique ID based on current time and a random value
};
namespace std {
    template<>
    struct hash<ShoppingCart> {
        size_t operator()(const ShoppingCart& cart) const {
            return hash<std::string>()(cart.getId());
        }
    };
}
#endif // SHOPPING_CART_H
