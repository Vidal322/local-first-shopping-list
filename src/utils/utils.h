
#ifndef G11_UTILS_H
#define G11_UTILS_H

#include <regex>
#include <string>
#include <vector>
#include <sstream>
#include <unordered_set>
#include <openssl/sha.h>
#include <chrono>
#include <iomanip>
#include "shoppingCart.h"

class ShoppingCart;
class Utils {

public:
    Utils() = default;
    static std::vector<std::string> split(const std::string &str, char delimiter);
    static std::chrono::time_point<std::chrono::system_clock> string_to_time_point(const std::string& str);
    static ShoppingCart parseCart(const std::string& cart);
    static std::string sha256(const std::string& id);
};

#endif //G11_UTILS_H
