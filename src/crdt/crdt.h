#ifndef ADD_WIN_SET
#define ADD_WIN_SET

#include <unordered_set>
#include <iostream>
#include <string>
#include <sstream>

#include "crdt.h"
#include "crdtElement.h"  // Include the Element header file
#include "../shopping_cart/item.h"

template <typename T>
class AddWinSet {
public:
    void add(T&& value);                  // Adds an element with a unique timestamp
    void rmv(const T& value);             // Removes elements by value
    void merge(const AddWinSet<T>& other);  // Merges with another AddWinSet
    bool contains(const T& value) const;  // Checks if the set contains the element
    void display() const;                 // Prints elements in the set
    std::string toString() const;         // Converts the set to a string representation
    void addElement(T&& value);
    void addElement(const Element<T>&& element);
    void addRemovedElement(T&& value);
    void addRemovedElement(const Element<T>&& element);
    void addRemovedElement(const std::string& id);
    std::unordered_set<Element<T>> getElements();
    std::unordered_set<std::string> getRemovedIds();

private:
    std::unordered_set<Element<T>> elements;  // Stores unique elements with timestamps
    std::unordered_set<std::string> removedIds;  // Stores ids of removed elements
};

#include "crdt.tpp"  // Include the implementation file

#endif
