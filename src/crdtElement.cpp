#ifndef CRDT_ELEMENT
#define CRDT_ELEMENT
#include <iostream>
#include <chrono>
#include <string>

template <typename T>  
class Element { 

public:

    // Element(const T& val)
    //     :   value(val), timestamp(
    //         std::chrono::system_clock::now()),
    //         id(generateUniqueId()) {}
    
    Element(T&& val)
        :   value(std::move(val)), timestamp(
            std::chrono::system_clock::now()),
            id(generateUniqueId()) {}

    const T& getValue() const {
        return value;
    }

    const std::chrono::time_point<std::chrono::system_clock>& getTimestamp() const {
        return timestamp;
    }

    const std::string& getId() const {
        return id;
    }

    // Overload < operator to allow Element to be used in a std::set
    bool operator<(const Element& other) const {
        return timestamp < other.timestamp;
    }

    // Overload == operator to allow Element to be used in a std::set
    bool operator==(const Element& other) const {
        return id == other.id;
    }

private:
    T value;
    std::chrono::time_point<std::chrono::system_clock> timestamp;
    std::string id; // Unique identifier for each element
    

    // Generate a unique ID for each element
    static std::string generateUniqueId() {
        static int counter = 0; // Incremental counter for uniqueness
        return std::to_string(std::chrono::system_clock::now().time_since_epoch().count()) + "_" + std::to_string(counter++); // TODO: Gerar numero aleatório com has com um numero proprio do cliente e do item
    }

};

    // Specialize std::hash for Element<T>
    namespace std {
        template <typename T>
        struct hash<Element<T>> {
            size_t operator()(const Element<T>& elem) const {
                return hash<string>()(elem.getId()); // Hash based on the unique ID
            }
        };
    }

#endif