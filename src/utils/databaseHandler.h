#ifndef DATABASEHANDLER
#define DATABASEHANDLER

#include "../shopping_cart/shoppingCart.cpp"

class DatabaseHandler{

    static void saveLocally(ShoppingCart cart);
    static ShoppingCart loadLocally(std::string id);


};

#endif