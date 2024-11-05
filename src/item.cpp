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
