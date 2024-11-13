#ifndef NODE
#define NODE

#include <iostream>
#include <queue>
#include <utility>
#include "../shopping_cart/shoppingCart.h"
#include "../utils/zhelpers.hpp"

class Node{

    private:
        std::string id;
        std::unordered_set<ShoppingCart*> shoppingCarts;
        std::queue<std::string> queue;

    public:

        explicit Node(std::string id){
            this->id = std::move(id);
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

        void writeQueue(const std::string& message){
            queue.push(message);
        };

        [[noreturn]] void replyToClient() {
            zmq::context_t context(1);
            zmq::socket_t responder(context, ZMQ_REP);
            responder.connect("tcp://localhost:5560");
            while (true) {
                //  Wait for next request from client
                std::string string = s_recv(responder);
                std::cout << "Received message: " << string << std::endl;
                // Do some 'work'
                sleep(1);
                writeQueue(string);
                //  Send reply back to client
                s_send(responder, std::to_string(this->queue.size()));
            }
        }
};

#endif