//
// Created by fgonc on 13/11/2024.
//

#ifndef G11_CLIENT_H
#define G11_CLIENT_H

#include <iostream>
#include "shoppingCart.h"
#include "../utils/zhelpers.hpp"
#include "../utils/utils.h"

class Client{
public:
    Client();
    ShoppingCart get(const std::string& key);
private:
};

#endif //G11_CLIENT_H
