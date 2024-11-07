#ifndef NODE
#define NODE

#include <iostream>
#include <queue>
#include "../shoppingCart.cpp"
#include "../../utils/zhelpers.hpp"


class Node{

    private:
        std::string id;
        std::unordered_set<ShoppingCart*> shoppingCarts;
        std::queue<std::string> queue;

    public:

        Node(std::string id){
            this->id = id;
            this->shoppingCarts = std::unordered_set<ShoppingCart*>();
            this->queue = std::queue<std::string>();
        }

        void addShoppingCart(ShoppingCart& cart){
            shoppingCarts.insert(&cart);
        }

        std::string readQueue(){
            std::string message = queue.front();
            queue.pop();
            return message;
        };

        void writeQueue(std::string message){
            queue.push(message);
        };

        void

        void subToXPub(){

        }
};

#endif