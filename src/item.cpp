#ifndef ITEM
#define ITEM

#include <iostream>
#include <string>


class Item {

    public:
        Item(std::string name) {
            this->name = name;
        }

        std::string getName() {
            return this->name;
        }

        std::string toString() {
            return this->name;
        }

    private:
        std::string name;

};

#endif
