//
// Created by Bernardo on 07/12/2024.
//

#ifndef MENU_H
#define MENU_H

#include <iostream>
#include <string>
#include "client.h"

using namespace std;
class Menu {
public:
    Menu();
    int showMenu(Client& client);
};

#endif //MENU_H
