#ifndef G11_CLIENT_H
#define G11_CLIENT_H

#include <iostream>
#include "shoppingCart.h"
#include "../utils/zhelpers.hpp"
#include "../utils/utils.h"

class Client {
public:
    Client(int id);
    std::string getCardId();
    void get(const std::string& message);
    void put(const ShoppingCart& cart);
    ShoppingCart getCart();

private:
    int clientId;
    ShoppingCart cart;
    zmq::socket_t connect(zmq::context_t& context);
    void disconnect(zmq::socket_t& client);
};

#endif // G11_CLIENT_H