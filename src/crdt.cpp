#ifndef ADD_WIN_SET
#define ADD_WIN_SET

#include <set>
#include <iterator>
#include <algorithm>
#include "crdtElement.cpp"


template <typename T>
class AddWinSet { //Unique identifier for each element necessário??? Como é que o criamos?
    
public:

    std::set<Element<T>> getElements(){
        return elements;
    }

    std::set<Element<T>> getRemovedElements(){
        return removedElements;
    }

    // Adds an element with a unique timestamp
    void addElement(const T& value) {
        Element<T> element = {value};
        elements.insert(element);
    }

    void addElement(const Element<T>& element) {
        elements.insert(element);
    }

    void addRemovedElement(const T& value) {
        Element<T> element = {value};
        removedElements.insert(element);
    }

    void addRemovedElement(const Element<T>& element) {
        removedElements.insert(element);
    }

    // Checks if the element exists,
    // if it does, add it to the removedElements set
    void rmv(const T& value) {
        auto it = std::find_if(elements.begin(), elements.end(), [value](const Element<T>& elem) {
            return elem.getValue() == value;
        });
        if (it != elements.end()) {
            removedElements.insert({value});
        }

    }
    
    // Merge with another AddWinSet
    void merge(const AddWinSet<T>& other) {
        elements.insert(other.elements.begin(), other.elements.end());
        removedElements.insert(other.removedElements.begin(), other.removedElements.end());
    }

    // Check if an element exists in the Elements set and doesn't in the removedElements set
    bool contains(const T& value) const {
        bool exists = std::find_if(elements.begin(), elements.end(), [value](const Element<T>& elem) {
            return elem.getValue() == value;
        }) != elements.end();

        bool removed = std::find_if(removedElements.begin(), removedElements.end(), [value](const Element<T>& elem) {
            return elem.getValue() == value;
        }) != removedElements.end();

        return exists && !removed;
    }


    // Print the elements in the set
    void display() const {
        std::cout << "{ ";
        for (const auto& elem : elements) {
        bool removed = std::find_if(removedElements.begin(), removedElements.end(), [elem](const Element<T>& e) {
            return e.getValue() == elem.getValue();
        }) != removedElements.end();
            if (!removed) {
                std::cout << elem.getValue()->toString() << " ";
            }
        }
        std::cout << "}" << std::endl;
    }   

private:
    std::set<Element<T>> elements; // stores unique elements with timestamps
    std::set<Element<T>> removedElements; // stores removed elements with timestamps
};

// int main() {
//     AddWinSet<std::string> replica1;
//     replica1.add("apple"); 
//     replica1.add("banana");// { banana }
//     replica1.rmv("apple");
//     std::cout << "Replica 1 contents: " << std::endl;
//     replica1.display(); 

//     AddWinSet<std::string> replica2;
//     replica2.add("cherry"); // { cherry }
//     std::cout << "Replica 2 contents:" << std::endl;
//     replica2.display(); 
//     std::cout << "\n";

//     std::cout << "Merged Content: " << std::endl;
//     replica2.merge(replica1);
//     replica2.display(); // { banana cherry }


//     return 0;
// }

#endif
