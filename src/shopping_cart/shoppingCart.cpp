#include "shoppingCart.h"

#include <utility>

// Default constructor
ShoppingCart::ShoppingCart() {
    this->id = generateUniqueId();
    this->items = AddWinSet<Item*>();
}

// Constructor with the set of items (used for creating a cart with predefined items)
ShoppingCart::ShoppingCart(AddWinSet<Item*>&& items) {
    this->items = std::move(items);
}

// Constructor with the id and the set of items (used for loading from the database)
ShoppingCart::ShoppingCart(std::string id, const AddWinSet<Item*>& items) {
    this->id = std::move(id);
    this->items = items;
}

// Getter for id
std::string ShoppingCart::getId() const {
    return id;
}

// Getter for items
AddWinSet<Item*> ShoppingCart::getItems() const {
    return items;
}

// Merge another ShoppingCart's items
void ShoppingCart::merge(const AddWinSet<Item*>& other) {
    this->items.merge(other);
}

// Add an item to the cart
void ShoppingCart::addItem(Item*&& item) {
    items.add(std::move(item));
}

// Remove an item from the cart
void ShoppingCart::removeItem(Item* item) {
    this->items.rmv(item);
}

// Set the items (useful for database loading)
void ShoppingCart::setItems(const AddWinSet<Item*>& items){
    this->items = items;
}

// Print items in the cart
void ShoppingCart::printItems() const {
    std::cout << "Shopping Cart Items:" << std::endl;
    items.display();
}

// Convert shopping cart to string
std::string ShoppingCart::toString() const
{
    std::stringstream ss;
    ss << "ShoppingCart(Id: " << id << ")" << std::endl;
    ss << items.toString();
    return ss.str();
}

// Helper function to generate a unique ID, with SHA256
std::string ShoppingCart::generateUniqueId() {
    const auto now = std::chrono::system_clock::now();
    const auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();
    
    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<int> distribution(0, 99999);
    const int random_value = distribution(generator);
    
    std::stringstream ss;
    ss << now_ms << "_" << random_value;
    return Utils::sha256(ss.str());
}
