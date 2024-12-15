#ifndef CRDT_ELEMENT_TPP
#define CRDT_ELEMENT_TPP

#include "crdtElement.h"
#include <utility>

template <typename T>
T Element<T>::getValue() const {
    return value;
}

template <typename T>
const std::chrono::time_point<std::chrono::system_clock>& Element<T>::getTimestamp() const {
    return timestamp;
}

template <typename T>
const std::string& Element<T>::getId() const {
    return id;
}

// template <typename T>
// void Element<T>::setId(const std::string& new_id) {
//     this->id = new_id;
// }
//
// template <typename T>
// void Element<T>::setTimestamp(const std::chrono::time_point<std::chrono::system_clock>& new_timestamp) {
//     this->timestamp = new_timestamp;
// }

template <typename T>
Element<T>::Element(T&& val)
    : value(std::move(val)),
      timestamp(std::chrono::system_clock::now()),
      id(generateUniqueId()) {}

template <typename T>
Element<T>::Element(T&& val, const std::chrono::time_point<std::chrono::system_clock>& ts, std::string  id)
    : value(std::move(val)), timestamp(ts), id(std::move(id)) {}

template <typename T>
std::string Element<T>::generateUniqueId() {
    static int counter = 0;
    return std::to_string(std::chrono::system_clock::now().time_since_epoch().count()) + "_" + std::to_string(counter++);
}

template <typename T>
std::chrono::time_point<std::chrono::system_clock> Element<T>::string_to_time_point(const std::string&& str) {
    long long nanoseconds = std::stoll(str);
    return std::chrono::time_point<std::chrono::system_clock>(std::chrono::nanoseconds(nanoseconds));
}

template <typename T>
std::string Element<T>::time_point_to_string(const std::chrono::time_point<std::chrono::system_clock>& tp) {
    auto duration = tp.time_since_epoch();
    auto nanoseconds = std::chrono::duration_cast<std::chrono::nanoseconds>(duration).count();
    return std::to_string(nanoseconds);
}

template <typename T>
bool Element<T>::operator<(const Element& other) const {
    return timestamp < other.timestamp;
}

template <typename T>
bool Element<T>::operator==(const Element& other) const {
    return value == other.value;
}

template <typename T>
std::string Element<T>::toString() const {
    if (std::is_pointer<T>::value) {
        return "Element(" + id + ", " + value->toString() + ", " + time_point_to_string(timestamp) + ")";
    }
    return "Element(" + id + ", " + time_point_to_string(timestamp) + ")";
}

namespace std {
    template <typename T>
    size_t hash<Element<T>>::operator()(const Element<T>& elem) const {
        return hash<string>()(elem.getId());
    }
}

#endif // CRDT_ELEMENT_TPP
