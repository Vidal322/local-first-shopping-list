#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>
#include <algorithm>

class Item {
public:
    // Constructor
    Item(std::string&& name);

    // Getter
    std::string getName() const;

    // Convert item to string representation
    std::string toString() const;

private:
    std::string name;
    // Helper function to replace newlines in item names
    void replaceNewlines(std::string& str);
};

#endif // ITEM_H
