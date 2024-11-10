#ifndef CRDT_ELEMENT_H
#define CRDT_ELEMENT_H

#include <iostream>
#include <chrono>
#include <string>

template <typename T>
class Element {
public:
    // Constructors
    Element(T&& val);
    Element(const T&& val, const std::chrono::time_point<std::chrono::system_clock>& ts, const std::string& id);

    // Getters
    T getValue() const;
    const std::chrono::time_point<std::chrono::system_clock>& getTimestamp() const;
    const std::string& getId() const;

    // Static utility functions
    static std::string generateUniqueId();
    static std::chrono::time_point<std::chrono::system_clock> string_to_time_point(const std::string&& str);
    static std::string time_point_to_string(const std::chrono::time_point<std::chrono::system_clock>& tp);

    // Operator overloads
    bool operator<(const Element& other) const;
    bool operator==(const Element& other) const;

private:
    T value;
    std::chrono::time_point<std::chrono::system_clock> timestamp;
    std::string id;
};

// Hash specialization for Element<T>
namespace std {
    template <typename T>
    struct hash<Element<T>> {
        size_t operator()(const Element<T>& elem) const {
            return hash<string>()(elem.getId());
        }
    };
}

#include "crdtElement.tpp"

#endif
