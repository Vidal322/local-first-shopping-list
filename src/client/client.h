//
// Created by fgonc on 13/11/2024.
//

#ifndef G11_CLIENT_H
#define G11_CLIENT_H

#include <iostream>
#include "shoppingCart.h"
#include "../utils/zhelpers.hpp"

class Client{
public:
    Client();
    void synchronizeCart(const std::string& message);
private:
};

#endif //G11_CLIENT_H
