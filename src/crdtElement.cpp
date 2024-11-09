#ifndef CRDT_ELEMENT
#define CRDT_ELEMENT
#include <iostream>
#include <chrono>
#include <string>

template <typename T>  
class Element { 

public:

    T getValue() const{
        return value;
    }
    const std::chrono::time_point<std::chrono::system_clock>& getTimestamp() const{
        return timestamp;
    }

    const std::string& getId() const{
        return id;
    }

    void setId(const std::string& new_id){
        this->id = new_id;
    }

    void setTimestamp(const std::chrono::time_point<std::chrono::system_clock>& new_timestamp){
        this->timestamp = new_timestamp;
    }

    Element(T&& val)
        :   value(std::move(val)), timestamp(
            std::chrono::system_clock::now()),
            id(generateUniqueId()) {}

    Element(const T&& val, const std::chrono::time_point<std::chrono::system_clock>& ts, const std::string& id){
        value = std::move(val);
        timestamp = ts;
        this->id = id;
    }

    // Generate a unique ID for each element
    static std::string generateUniqueId() {
        static int counter = 0; // Incremental counter for uniqueness
        return std::to_string(std::chrono::system_clock::now().time_since_epoch().count()) + "_" + std::to_string(counter++); // TODO: Gerar numero aleatório com has com um numero proprio do cliente e do item
    }

    static std::chrono::time_point<std::chrono::system_clock> string_to_time_point(const std::string&& str) {
        long long nanoseconds = std::stoll(std::move(str)); 
        return std::chrono::time_point<std::chrono::system_clock>(std::chrono::nanoseconds(nanoseconds));
    }

    static std::string time_point_to_string(const std::chrono::time_point<std::chrono::system_clock>& tp) {
        
        auto duration = tp.time_since_epoch();
        auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count();

        return std::to_string(nanoseconds);
    }

    // Overload < operator to allow Element to be used in a std::set
    bool operator<(const Element& other) const {
        return timestamp < other.timestamp;
    }

    // Overload == operator to allow Element to be used in a std::set
    bool operator==(const Element& other) const {
        return id == other.id;
    }

    std::string toString() const {
        if constexpr (std::is_pointer<T>::value) {
            return "Element(" + id + ", " + value->toString() + ", " + time_point_to_string(timestamp) + ")";
        } else {
            return "Element(" + id + ", " + std::to_string(value) + ", " + time_point_to_string(timestamp) + ")";
        }
    }

private:
    T value;
    std::chrono::time_point<std::chrono::system_clock> timestamp;
    std::string id; // Unique identifier for each element
};

namespace std {
        template <typename T>
        struct hash<Element<T>> {
            size_t operator()(const Element<T>& elem) const {
                return hash<string>()(elem.getId()); // Hash based on the unique ID
            }
        };
    }

#endif