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
    void sendRequest(const std::string& message);

private:
    int clientId;
    ShoppingCart cart;
};

#endif // G11_CLIENT_H