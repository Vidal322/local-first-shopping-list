#ifndef DATABASEHANDLER
#define DATABASEHANDLER

#include <string>
#include "../shopping_cart/shoppingCart.h"
#include <fstream>
#include <sstream>
#include <filesystem>

class DatabaseHandler{
public:
    DatabaseHandler();
    DatabaseHandler(std::string id);
    void save(const ShoppingCart& cart);
    ShoppingCart load(const std::string& id);
private:
    std::string url; // URL of the database
};

#endif