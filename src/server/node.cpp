#include "node.h"


Node::Node(int id){
    this->id = id;
    this->shoppingCarts = std::unordered_set<ShoppingCart>();
    this->queue = std::queue<std::string>();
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
    std::string workerId = "Worker-" + std::to_string(id);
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

        std::cout << "Worker " << this->id << " received: " << request << std::endl;

        std::cout << "list size" << shoppingCarts.size() << std::endl;

        if( request.find("PUT") != std::string::npos){
            ShoppingCart newCart = Utils::parseCart(request);

            std::string newCartId = newCart.getId(); // here because if i used newCart.getId() directly in the if statement it would replace the cart alraedy in the shoppingCarts set

            if(getShoppingCart(newCartId).getId() == "nonexistent"){
                this->addShoppingCart(newCart);
                s_sendmore(worker, identity);  // Client identity
                s_sendmore(worker, std::string(""));       // Empty frame
                s_send(worker, "Cart added by Worker " + std::to_string(this->id));
            }
            else{
                getShoppingCart(newCartId).merge(newCart.getItems());
                auto items = getShoppingCart(newCartId).getItems();

                std::cout<< items.toString() << std::endl;

                s_sendmore(worker, identity);  // Client identity
                s_sendmore(worker, std::string(""));       // Empty frame
                s_send(worker, std::string("Cart already exists"));
            }
        }

        // Send the reply back
        //s_sendmore(worker, identity);  // Client identity
        //s_sendmore(worker, std::string(""));       // Empty frame
        //s_send(worker, "Processed by Worker " + std::to_string(this->id));
    }
}