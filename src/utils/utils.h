
#ifndef G11_UTILS_H
#define G11_UTILS_H

#include <regex>
#include <string>
#include <vector>
#include "../utils/zhelpers.hpp"
#include <sstream>
#include <unordered_set>
#include <chrono>
#include <iomanip>
#include "../shopping_cart/shoppingCart.h"

class ShoppingCart;
class Utils {

public:
    Utils() = default;
    static std::vector<std::string> split(const std::string &str, char delimiter);
    static std::chrono::time_point<std::chrono::system_clock> string_to_time_point(const std::string& str);
    static ShoppingCart parseCart(const std::string& cart);
    static std::string sha256(const std::string id);
    static const char* hex_char_to_bin(char c);
    static unsigned long long hex_str_to_bin_str(const std::string hex);
    static std::string generateUniqueId();
    static void receiveEmptyFrame(zmq::socket_t& socket);
};

#endif //G11_UTILS_H
