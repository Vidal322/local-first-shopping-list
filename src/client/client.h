#ifndef G11_CLIENT_H
#define G11_CLIENT_H

#include <iostream>
#include "shoppingCart.h"
#include "../utils/zhelpers.hpp"
#include "../utils/utils.h"

class Client {
public:
    Client(int id);
    void get(const std::string& message);

private:
    int clientId;
    zmq::socket_t connect(zmq::context_t& context);
};

#endif // G11_CLIENT_H