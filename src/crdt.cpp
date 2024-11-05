#ifndef ADD_WIN_SET
#define ADD_WIN_SET

#include <unordered_set>
#include <iterator>
#include <algorithm>
#include <string>
#include "crdtElement.cpp"


template <typename T>
class AddWinSet { //Unique identifier for each element necessário??? Como é que o criamos?
    
public:

    // Adds an element with a unique timestamp
    void add(const T& value) {
        Element<T> element = {value};
        elements.insert(element);
    }

    // Finds all elements with the given value and adds their ids to the removedIds set
    void rmv(const T& value) {
        for (auto it = elements.begin(); it != elements.end(); it++) {
            if (it->value == value) {
                removedIds.insert(it->id);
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
            if(elem.value == value) {
                if (removedIds.find(elem.id) == removedIds.end())
                    return true;
            }
        }
        return false;
    }


    // Print the elements in the set
    void display() const {
        std::cout << "{ ";
        for (const Element<T>& elem : elements) {
            if (removedIds.find(elem.id) == removedIds.end())
                std::cout << elem.value->toString() << " ";
            }
        std::cout << "}" << std::endl;
    }   

private:
    std::unordered_set<Element<T>> elements; // stores unique elements with timestamps
    std::unordered_set<std::string> removedIds; // stores ids of removed elements (adds that were removed)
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
