#ifndef DATABASEHANDLER
#define DATABASEHANDLER

#include <string>
#include "../shopping_cart/shoppingCart.h"
#include <fstream>
#include <sstream>
class DatabaseHandler{

    static void saveLocally(ShoppingCart cart);
    static ShoppingCart loadLocally(std::string id);

};

#endif