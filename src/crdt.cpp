#ifndef ADD_WIN_SET
#define ADD_WIN_SET

#include <unordered_set>
#include <iterator>
#include <algorithm>
#include <string>
#include <sstream>
#include "crdtElement.cpp"


template <typename T>
class AddWinSet {
    
public:

    AddWinSet() {
        elements = std::unordered_set<Element<T>>();
        removedIds = std::unordered_set<std::string>();
    }

    std::unordered_set<Element<T>> getElements(){
        return elements;
    }

    std::unordered_set<std::string> getRemovedIds(){
        return removedIds;
    }

    // Adds an element with a unique timestamp
    void addElement(T&& value) {
        Element<T> element(std::move(value));
        elements.insert(std::move(element));
    }

    void addElement(const Element<T>&& element) {
        elements.insert(std::move(element));
    }

    void addRemovedElement(T&& value) { // for database loading
        Element<T> element(std::move(value));
        removedIds.insert(std::move(element.getId()));
    }

    void addRemovedElement(const Element<T>&& element) { // for database loading
        removedIds.insert(std::move(element.getId()));
    }

    void addRemovedElement(const std::string& id) {
        removedIds.insert(id);
    }

    // Finds all elements with the given value and adds their ids to the removedIds set
    void rmv(const T& value) {
        for (auto it = elements.begin(); it != elements.end(); it++) {
            if (it->getValue() == value) {
                removedIds.insert(it->getId());
            }
        }
    }
    
    // Merge with another AddWinSet
    void merge(const AddWinSet<T>& other) {
        elements.insert(other.elements.begin(), other.elements.end());
        removedIds.insert(other.removedIds.begin(), other.removedIds.end());
    }

    // Checks if there is an element in the elemnts set with the given value
    // and if the element is not in the removedIds set
    bool contains(const T& value) const {
        for (const Element<T>& elem : elements) {
            if(elem.getValue() == value) {
                if (removedIds.find(elem.getId()) == removedIds.end())
                    return true;
            }
        }
        return false;
    }


    // Print the elements in the set   // TODO: Havemos de precisar de um toString() para depois mandar no ZMQ
    void display() const {
        std::cout << "{ ";
        for (const Element<T>& elem : elements) {
            if (removedIds.find(elem.getId()) == removedIds.end())
                std::cout << elem.getValue()->toString() << " ";
            }
        std::cout << "}" << std::endl;
    }

    std::string toString() const {
        std::stringstream ss;
        ss << "AddWinSet({ " << std::endl;
        ss << "Elements: " << std::endl;
        for (const Element<T>& elem : elements) {
            if (removedIds.find(elem.getId()) == removedIds.end())
                ss << elem.toString() << std::endl;
        }
        ss << "}" << std::endl;
        ss << "{" << std::endl;
        ss << "RemovedIds: " << std::endl;
        for (const std::string& id : removedIds) {
            ss << '#' << id << std::endl;
        }
        ss << "}" << std::endl;
        ss << ")" << std::endl;
        return ss.str();
    }

private:
    std::unordered_set<Element<T>> elements; // stores unique elements with timestamps
    std::unordered_set<std::string> removedIds; // stores ids of removed elements (adds that were removed)
};

#endif