#include "item.h"

// Constructor
Item::Item(std::string& name) { // TODO: Consider rvalue for optimization
    replaceNewlines(name); // Replaces newlines to avoid DB errors
    this->name = name;
}

Item::Item(const char* name)
{
    this->name = name;
}


// Getter
std::string Item::getName() const {
    return this->name;

}

// Setter
void Item::setName(const std::string& new_name) {
    this->name = new_name;
}

// Convert item to string representation
std::string Item::toString() const {
    return this->name;
}

// Helper function to replace newlines in item names
void Item::replaceNewlines(std::string& str) {
    size_t pos = 0;
    while ((pos = str.find("\r\n", pos)) != std::string::npos) {
        str.replace(pos, 2, " ");
        pos += 1;
    }
    std::replace(str.begin(), str.end(), '\n', ' ');
}

bool Item::operator==(const Item& other) const {
    return name == other.name;
}
