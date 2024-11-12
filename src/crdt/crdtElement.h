#ifndef CRDT_ELEMENT_H
#define CRDT_ELEMENT_H

#include <chrono>
#include <string>
#include <functional>

template <typename T>
class Element {
public:
    T getValue() const;
    const std::chrono::time_point<std::chrono::system_clock>& getTimestamp() const;
    const std::string& getId() const;

    void setId(const std::string& new_id);
    void setTimestamp(const std::chrono::time_point<std::chrono::system_clock>& new_timestamp);

    explicit Element(T&& val);
    Element(T&& val, const std::chrono::time_point<std::chrono::system_clock>& ts, std::string  id);

    static std::string generateUniqueId();
    static std::chrono::time_point<std::chrono::system_clock> string_to_time_point(const std::string&& str);
    static std::string time_point_to_string(const std::chrono::time_point<std::chrono::system_clock>& tp);

    bool operator<(const Element& other) const;
    bool operator==(const Element& other) const;
    std::string toString() const;

private:
    T value;
    std::chrono::time_point<std::chrono::system_clock> timestamp;
    std::string id;
};

namespace std {
    template <typename T>
    struct hash<Element<T>> {
        size_t operator()(const Element<T>& elem) const;
    };
}

#include "crdtElement.tpp" // Include implementation

#endif // CRDT_ELEMENT_H
