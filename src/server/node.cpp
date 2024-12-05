#include "node.h"

#include <databaseHandler.h>


Node::Node(int id){
    this->id =  "Worker-" + std::to_string(id);
    this->queue = std::queue<std::string>();
}

std::string Node::getId() const{
    return this->id;
}

void Node::addShoppingCart(ShoppingCart& cart){
    shoppingCarts.insert(cart);
}

std::string Node::readQueue(){
    std::string message = queue.front();
    queue.pop();
    return message;
};

void Node::writeQueue(const std::string& message){
    queue.push(message);
};

[[noreturn]] void Node::start() {
    zmq::context_t context(1);
    zmq::socket_t worker(context, ZMQ_REQ);

    // Set a unique identity for the worker
    std::string workerId = this->id;
    worker.setsockopt(ZMQ_IDENTITY, workerId.c_str(), workerId.size());
    worker.connect("tcp://localhost:5560");

    // Send a registration message to the broker
    std::cout << "Worker " << id << " registering..." << std::endl;
    s_send(worker, std::string("REGISTER"));
    sleep(1); // Wait for the registration to complete

    while (true) {
        // Receive a message
        std::string identity = s_recv(worker);  // Client identity
        Utils::receiveEmptyFrame(worker);       // Empty frame
        std::string request = s_recv(worker);   // Actual request
        Utils::receiveEmptyFrame(worker);  //Empty frame
        std::string data = s_recv(worker); //cartId or cart, depending on the request

        std::cout << "Worker " << this->id << " received: " << request << std::endl;
        std::cout << "Data: " << data << std::endl;

        if (request == "PUT") {
            dealWithPut(data, identity, worker);
        } else if (request == "GET") {
            dealWithGet(data, identity, worker);
        } else {
            sendErrorMessage("Request operation not recognized, message sent: " + request, identity, worker);
        }
    }
}

void Node::dealWithPut(const std::string& data, const std::string& clientAddr, zmq::socket_t& worker) {
    ShoppingCart newCart = Utils::parseCart(data);

    std::string newCartId = newCart.getId(); // here because if i used newCart.getId() directly in the if statement it would replace the cart alraedy in the shoppingCarts set

    ShoppingCart cart = DatabaseHandler::loadfromServer(newCartId, this->id);

    if (cart.getId() == "nonexistent"){
        DatabaseHandler::saveCartonServer(newCart, this->id);
        s_sendmore(worker, clientAddr);
        s_sendmore(worker, std::string(""));
        s_send(worker, std::string("Cart added successfully"));
    } else {
        std::cout << "here1" << std::endl;
        cart.merge(newCart.getItems());
        std::cout << "here2" << std::endl;
        DatabaseHandler::saveCartonServer(cart, this->id);
        std::cout << "here3" << std::endl;
        s_sendmore(worker, clientAddr);
        std::cout << "here4" << std::endl;
        s_sendmore(worker, std::string(""));
        std::cout << "here5" << std::endl;
        s_send(worker, std::string("Cart updated successfully"));
    }

        s_sendmore(worker, clientAddr);  // Client identity
        s_sendmore(worker, std::string(""));       // Empty frame
        s_send(worker, std::string("Cart already exists"));
    }
}

void Node::dealWithGet(const std::string &cartId, const std::string &clientAddr, zmq::socket_t &worker) {
    ShoppingCart cart = DatabaseHandler::loadfromServer(cartId, id);
    if (cart.getId() == "nonexistent") {
        return sendErrorMessage("Cart " + cart.getId() + " not found", clientAddr, worker);
    }
    s_sendmore(worker, clientAddr);  // Client identity
    s_sendmore(worker, std::string(""));       // Empty frame
    s_send(worker, cart.toString());
}

void Node::sendErrorMessage(const std::string &message, const std::string &clientAddr, zmq::socket_t &worker) {
    s_sendmore(worker, clientAddr);  // Client identity
    s_sendmore(worker, std::string(""));       // Empty frame
    s_send(worker, message);
}
