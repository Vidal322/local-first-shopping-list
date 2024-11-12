#include "crdt.h"


template <typename T>
void AddWinSet<T>::add(T&& value) {
    Element<T> element(std::move(value));
    elements.insert(std::move(element));
}

template <typename T>
void AddWinSet<T>::rmv(const T& value) {
    for (auto it = elements.begin(); it != elements.end(); ++it) {
        if (it->getValue() == value) {
            removedIds.insert(it->getId());
        }
    }
}

template <typename T>
void AddWinSet<T>::merge(const AddWinSet<T>& other) {
    elements.insert(other.elements.begin(), other.elements.end());
    removedIds.insert(other.removedIds.begin(), other.removedIds.end());
}

template <typename T>
bool AddWinSet<T>::contains(const T& value) const {
    for (const Element<T>& elem : elements) {
        if (elem.getValue() == value && removedIds.find(elem.getId()) == removedIds.end()) {
            return true;
        }
    }
    return false;
}

template <typename T>
void AddWinSet<T>::display() const {
    std::cout << "{ ";
    for (const Element<T>& elem : elements) {
        if (removedIds.find(elem.getId()) == removedIds.end()) {
            std::cout << elem.getValue() << " ";
        }
    }
    std::cout << "}" << std::endl;
}

template <typename T>
std::string AddWinSet<T>::toString() const {
    std::stringstream ss;
    ss << "AddWinSet({ " << std::endl;
    ss << "Elements: " << std::endl;
    for (const Element<T>& elem : elements) {
        if (removedIds.find(elem.getId()) == removedIds.end()) {
            ss << elem.toString() << std::endl;
        }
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

template <typename T>
void AddWinSet<T>::addElement(T&& value) {
    Element<T> element(std::move(value));
    elements.insert(std::move(element));
}
template <typename T>
void AddWinSet<T>::addElement(const Element<T>&& element) {
    elements.insert(std::move(element));
}
template <typename T>
void AddWinSet<T>::addRemovedElement(T&& value) { // for database loading
    Element<T> element(std::move(value));
    removedIds.insert(std::move(element.getId()));
}
template <typename T>
void AddWinSet<T>::addRemovedElement(const Element<T>&& element) { // for database loading
    removedIds.insert(std::move(element.getId()));
}
template <typename T>
void AddWinSet<T>::addRemovedElement(const std::string& id) {
    removedIds.insert(id);
}

template <typename T>
std::unordered_set<Element<T>> AddWinSet<T>::getElements(){
    return elements;
}
template <typename T>
std::unordered_set<std::string> AddWinSet<T>::getRemovedIds(){
    return removedIds;
}


