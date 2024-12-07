#include "node.h"

#include <databaseHandler.h>


Node::Node(int id): id("Worker-" + std::to_string(id)) {
    this->queue = std::queue<std::string>();
}

std::string Node::getId() const{
    return this->id;
}

std::string Node::readQueue(){
    std::string message = queue.front();
    queue.pop();
    return message;
};

void Node::writeQueue(const std::string& message){
    queue.push(message);
};

std::unique_ptr<zmq::socket_t> Node::connect(zmq::context_t &context) const {

    auto worker = std::make_unique<zmq::socket_t>(context, ZMQ_DEALER);
    // Set a unique identity for the worker
    std::string workerId = id;
    worker->setsockopt(ZMQ_IDENTITY, workerId.c_str(), workerId.size());
    worker->connect ("tcp://localhost:5560");

    int linger = 0;
    worker->setsockopt (ZMQ_LINGER, &linger, sizeof (linger));
    s_send(*worker, std::string("REGISTER"));
    return worker;
}

[[noreturn]] void Node::start() {
    zmq::context_t context(1);
    auto worker = connect(context);

    // Send a registration message to the broker
    std::cout <<  id << " registering..." << std::endl;
    sleep(1); // Wait for the registration to complete

    while (true) {
        // Receive a message
        Utils::receiveEmptyFrame(*worker);
        std::cout << "Received something" << std::endl;
        std::string identity = s_recv(*worker);  // Client identity
        Utils::receiveEmptyFrame(*worker);       // Empty frame
        std::string request = s_recv(*worker);   // Actual request
        Utils::receiveEmptyFrame(*worker);  // Empty frame
        std::string data = s_recv(*worker); // cartId or cart, depending on the request

        //std::cout << this->id << " received: " << request << std::endl;
        //std::cout << "Data: " << data << std::endl;

        if (request == "PUT") {
            dealWithPut(data, identity, std::move(worker));
        } else if (request == "GET") {
            dealWithGet(data, identity, std::move(worker));
        } else {
            sendErrorMessage("Request operation not recognized, message sent: " + request, identity, std::move(worker));
        }
    }
}

void Node::dealWithPut(const std::string& data, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker) {
    ShoppingCart newCart = Utils::parseCart(data);

    std::string newCartId = newCart.getId(); // here because if i used newCart.getId() directly in the if statement it would replace the cart alraedy in the shoppingCarts set

    ShoppingCart cart = DatabaseHandler::loadfromServer(newCartId, this->id);

    std::cout << "Cart id: " << cart.getId() << std::endl;

    if (cart.getId() == "nonexistent"){
        DatabaseHandler::saveCartonServer(newCart, this->id);
        s_sendmore(*worker, clientAddr);
        s_sendmore(*worker, std::string(""));
        s_send(*worker, std::string("Cart added successfully"));
        std::cout << "Cart added successfully" << std::endl;
    } else {
        cart.merge(newCart.getItems());
        DatabaseHandler::saveCartonServer(cart, this->id);
        s_sendmore(*worker, clientAddr);
        s_sendmore(*worker, std::string(""));
        s_send(*worker, std::string("Cart updated successfully"));
        std::cout << "Cart updated successfully" << std::endl;
    }
    std::cout << " " << std::endl;
}

void Node::dealWithGet(const std::string &cartId, const std::string &clientAddr, const std::unique_ptr<zmq::socket_t> &worker) {
    ShoppingCart cart = DatabaseHandler::loadfromServer(cartId, id);
    if (cart.getId() == "nonexistent") {
        sendErrorMessage("Cart " + cart.getId() + " not found", clientAddr, worker);
    }
    else{
        s_sendmore(*worker, clientAddr);  // Client identity
        s_sendmore(*worker, std::string(""));       // Empty frame
        s_send(*worker, cart.toString()); // The cart
    }

}

void Node::sendErrorMessage(const std::string &message, const std::string &clientAddr, const std::unique_ptr<zmq::socket_t> &worker) {
    s_sendmore(*worker, clientAddr);  // Client identity
    s_sendmore(*worker, std::string(""));       // Empty frame
    s_send(*worker, message);
}
