#ifndef DATABASEHANDLER
#define DATABASEHANDLER

#include <string>
#include "../shopping_cart/shoppingCart.h"
#include <fstream>
#include <sstream>
#include <filesystem>

class DatabaseHandler{
public:
    static void saveLocally(const ShoppingCart& cart);
    static ShoppingCart loadLocally(const std::string& id);
    static void saveCartonServer(const ShoppingCart& cart, const std::string& nodeId);
    static ShoppingCart loadfromServer(const std::string& id, const std::string& nodeId);
private:
    static void save(const ShoppingCart& cart, const std::string& directoryURL, bool canCreateDir = false);
    static ShoppingCart load(const std::string& id, const std::string& directoryURL);
};

#endif