#include "node.h"


Node::Node(int id){
    this->id = id;
    this->shoppingCarts = std::unordered_set<ShoppingCart*>();
    this->queue = std::queue<std::string>();
}

void Node::addShoppingCart(ShoppingCart& cart){
    shoppingCarts.insert(&cart);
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
    zmq::socket_t worker(context, ZMQ_DEALER);

    // Set a unique identity for the worker
    std::string workerId = "Worker-" + std::to_string(id);
    worker.setsockopt(ZMQ_IDENTITY, workerId.c_str(), workerId.size());
    worker.connect("tcp://localhost:5560");

    // Send a registration message to the broker
    std::cout << "Worker " << id << " registering..." << std::endl;
    s_send(worker, std::to_string(this->id));
    s_send(worker, std::string(""));
    s_send(worker, std::string("REGISTER"));

    while (true) {
        // Receive a message
        std::string identity = s_recv(worker);  // Client identity
        std::string empty = s_recv(worker);     // ZMQ sends an empty frame to separate meta data
        std::string request = s_recv(worker);   // Actual request

        std::cout << "Worker " << this->id << " received: " << request << std::endl;

        // Simulate processing
        sleep(1);

        // Send the reply back
        s_sendmore(worker, std::to_string(this->id));  // Worker identity
        s_sendmore(worker, std::string(""));       // Empty frame
        s_send(worker, "Processed by Worker " + std::to_string(this->id));
    }
}