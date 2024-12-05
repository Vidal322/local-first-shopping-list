#ifndef G11_CLIENT_H
#define G11_CLIENT_H

#include <iostream>
#include "shoppingCart.h"
#include "../utils/zhelpers.hpp"
#include "../utils/utils.h"

class Client {
public:
    Client();
    explicit Client(std::string id);
    void loadCartFromLocal(const std::string& id);
    void addItem(Item* item);
    void removeItem(Item* item);
    void saveCurrentCartToLocal();
    void get(const std::string& message);
    void put(const ShoppingCart& cart);
private:
    std::string clientId;
    ShoppingCart currentCart;
    zmq::socket_t connect(zmq::context_t& context);
};

#endif // G11_CLIENT_H