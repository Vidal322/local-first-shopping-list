#include "node.h"

#include <databaseHandler.h>


Node::Node(int id){
    this->id = "Worker-" + std::to_string(id);
    this->shoppingCarts = std::unordered_set<ShoppingCart>();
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

ShoppingCart Node::getShoppingCart(const std::string& cartID){
    std::cout << "cartID" << cartID << std::endl;
    for (auto cart : this->shoppingCarts){
        std::cout << "cart->getId()" << cart.getId() << std::endl;
        if (cart.getId() == cartID){
            return cart;
        }
    }
    return ShoppingCart("nonexistent", AddWinSet<Item*>());
}

[[noreturn]] void Node::start() {
    zmq::context_t context(1);
    zmq::socket_t worker(context, ZMQ_REQ);

    // Set a unique identity for the worker
    std::string workerId = id;
    worker.setsockopt(ZMQ_IDENTITY, workerId.c_str(), workerId.size());
    worker.connect("tcp://localhost:5560");

    // Send a registration message to the broker
    std::cout <<  id << " registering..." << std::endl;
    s_send(worker, std::string("REGISTER"));
    sleep(1); // Wait for the registration to complete

    while (true) {
        // Receive a message
        std::string identity = s_recv(worker);  // Client identity
        Utils::receiveEmptyFrame(worker);       // Empty frame
        std::string request = s_recv(worker);   // Actual request
        Utils::receiveEmptyFrame(worker);  // Empty frame
        std::string data = s_recv(worker); // cartId or cart, depending on the request

        std::cout << this->id << " received: " << request << std::endl;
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

    if(getShoppingCart(newCartId).getId() == "nonexistent"){
        this->addShoppingCart(newCart);
        s_sendmore(worker, clientAddr);  // Client identity
        s_sendmore(worker, std::string(""));       // Empty frame
        s_send(worker, "Cart added by " + this->id);
    }
    else{
        getShoppingCart(newCartId).merge(newCart.getItems());
        auto items = getShoppingCart(newCartId).getItems();

        std::cout<< items.toString() << std::endl;

        s_sendmore(worker, clientAddr);  // Client identity
        s_sendmore(worker, std::string(""));       // Empty frame
        s_send(worker, std::string("Cart already exists"));
    }
}

void Node::dealWithGet(const std::string &cartId, const std::string &clientAddr, zmq::socket_t &worker) {
    ShoppingCart cart = DatabaseHandler::loadfromServer(cartId, id);
    if (cart.getId() == "nonexistent") {
        sendErrorMessage("Cart " + cart.getId() + " not found", clientAddr, worker);
    }
    else{
        s_sendmore(worker, clientAddr);  // Client identity
        s_sendmore(worker, std::string(""));       // Empty frame
        s_send(worker, cart.toString()); // The cart
    }

}

void Node::sendErrorMessage(const std::string &message, const std::string &clientAddr, zmq::socket_t &worker) {
    s_sendmore(worker, clientAddr);  // Client identity
    s_sendmore(worker, std::string(""));       // Empty frame
    s_send(worker, message);
}
