#ifndef ITEM
#define ITEM

#include "item.h"

class Item {

    public:
        Item(std::string&& name) {
            replaceNewlines(name); // isto serve para depois nao dar erro a escrever na DB, já que usamos \n para separar os items.
            this->name = std::move(name);
        }

        std::string getName() const {
            return this->name;
        }

        std::string toString() const {
            return this->name;
        }

    private:
        std::string name;
        void replaceNewlines(std::string& str) {
            size_t pos = 0;
            while ((pos = str.find("\r\n", pos)) != std::string::npos) {
                str.replace(pos, 2, " ");  
                pos += 1; 
            }
            std::replace(str.begin(), str.end(), '\n', ' ');
        }
};

#endif