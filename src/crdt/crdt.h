#ifndef ADD_WIN_SET_H
#define ADD_WIN_SET_H

#include <unordered_set>
#include <string>
#include <iostream>
#include "crdtElement.h" 

template <typename T>
class AddWinSet {
public:
    AddWinSet();

    // Getters
    std::unordered_set<Element<T>> getElements() const;
    std::unordered_set<std::string> getRemovedIds() const;

    // Methods to add elements
    void addElement(T&& value);
    void addElement(const Element<T>&& element);
    void addRemovedElement(T&& value);
    void addRemovedElement(const Element<T>&& element);

    // Methods for removing and merging
    void rmv(const T& value);
    void merge(const AddWinSet<T>& other);

    // Check if an element is present
    bool contains(const T& value) const;

    // Display elements
    void display() const;

private:
    std::unordered_set<Element<T>> elements;      // Unique elements with timestamps
    std::unordered_set<std::string> removedIds;   // IDs of removed elements
};

#include "crdt.tpp"

#endif
