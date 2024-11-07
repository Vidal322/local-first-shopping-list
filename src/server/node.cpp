#ifndef Node
#define Node

#include <iostream>
#include <queue>
#include "../shoppingCart.cpp"


class Node{

    private:
        std::string id;
        AddWinSet<ShoppingCart*> shoppingCarts;
        std::queue<std::string> queue;

    public:

        Node(std::string id){
            this->id = id;
            this->shoppingCarts = AddWinSet<ShoppingCart*>();
            this->queue = std::queue<std::string>();
        }

        std::string readQueue(){
            std::string message = queue.front();
            queue.pop();
            return message;
        };

        void subToXPub(){

        }
};

#endif