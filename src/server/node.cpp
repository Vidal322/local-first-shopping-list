#ifndef NODE
#define NODE

#include <iostream>
#include <queue>
#include "../shopping_cart/shoppingCart.cpp"
#include "../utils/zhelpers.hpp"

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

        void replyToClient(){
            zmq::context_t context(1);
            zmq::socket_t responder(context, ZMQ_REP);
            responder.connect("tcp://localhost:5560");
            while(1)
            {
                //  Wait for next request from client
                std::string string = s_recv (responder);
                std::cout << "Received message: " << string << std::endl;
                // Do some 'work'
                sleep (1);
                writeQueue(string);
                //  Send reply back to client
                s_send (responder, std::to_string(this->queue.size()));
            }
        }

        void requestToBroker(){
            zmq::context_t context(1);
            zmq::socket_t requester(context, ZMQ_REQ);
            requester.connect("tcp://localhost:5559");
            for( int request = 0 ; request < 10 ; request++) {
                s_send (requester, std::string("Hello"));
                std::string string = s_recv (requester);
                std::cout << "Received reply " << request << " [" << string << "]" << std::endl;
            }
        }
};

#endif