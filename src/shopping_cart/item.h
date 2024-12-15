#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <string>
#include <algorithm>

class Item {
public:
    // Constructor
    Item(std::string& name);
    explicit Item(const char* name);

    // Getter
    std::string getName() const;
    // Setter
    void setName(const std::string& new_name);

    // Convert item to string representation
    std::string toString() const;

    bool operator==(const Item& other) const;


private:
    std::string name;
    // Helper function to replace newlines in item names
    static void replaceNewlines(std::string& str);
};

#endif // ITEM_H
