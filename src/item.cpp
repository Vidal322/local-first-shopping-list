#ifndef ITEM
#define ITEM

#include <iostream>
#include <string>
#include <algorithm>


class Item {

    public:
        Item(std::string name) {
            replaceNewlines(name); // isto serve para depois nao dar erro a escrever na DB, já que usamos \n para separar os items.
            this->name = name;
        }

        void replaceNewlines(std::string& str) {
            size_t pos = 0;
            while ((pos = str.find("\r\n", pos)) != std::string::npos) {
                str.replace(pos, 2, " ");  
                pos += 1; 
            }
            std::replace(str.begin(), str.end(), '\n', ' ');
        }

        std::string getName() {
            return this->name;
        }

        std::string toString() {
            return this->name;
        }

        int getTargetQuantity() {
            return this->targetQuantity;
        }
        
        void setTargetQuantity(int targetQuantity) {
            this->targetQuantity = targetQuantity;
        }

        void decrementTargetQuantity(int amount) {
            this->targetQuantity -= amount;
        }

        void incrementTargetQuantity(int amount) {
            this->targetQuantity += amount;
        }


    private:
        std::string name;
        int targetQuantity; // target quantity that decreases as items are acquired

};

#endif
