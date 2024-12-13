#include "node.h"

#include <databaseHandler.h>
#include <chrono>
#include <thread>


Node::Node(int id)
        :   id("Worker-" + std::to_string(id)),
            databaseHandler("../src/server/database/Worker-" + std::to_string(id) + "/shoppingCart_"),
            context(1)
{}

std::string Node::getId() const{
    return this->id;
}

std::unique_ptr<zmq::socket_t> Node::connect(zmq::context_t &context) const {

    auto worker = std::make_unique<zmq::socket_t>(context, ZMQ_DEALER);
    // Set a unique identity for the worker
    std::string workerId = id;
    worker->setsockopt(ZMQ_IDENTITY, workerId.c_str(), workerId.size());
    worker->connect("tcp://localhost:5560");

    int linger = 0;
    worker->setsockopt(ZMQ_LINGER, &linger, sizeof(linger));
    s_send(*worker, std::string("REGISTER"));
    return worker;
}

[[noreturn]] void Node::start() {
    auto worker = connect(context);

    // Start listening to isAlive requests
    std::thread(&Node::listenForIsAlive, this, std::ref(context)).detach();

    std::cout << id << " registering..." << std::endl;
    sleep(1); // Wait for the registration to complete

    while (true) {
        zmq::pollitem_t items[] = {
            { *worker, 0, ZMQ_POLLIN, 0 }
        };

        zmq::poll(items, 1, -1);

        if (items[0].revents & ZMQ_POLLIN) {
            // Process messages from the broker
            Utils::receiveEmptyFrame(*worker);
            std::string identity = s_recv(*worker);  // Client identity
            Utils::receiveEmptyFrame(*worker);       // Empty frame
            std::string request = s_recv(*worker);   // Actual request
            Utils::receiveEmptyFrame(*worker);  // Empty frame
            std::string data = s_recv(*worker); // cartId or cart, depending on the request
            std::cout << id << " received request: " << request << std::endl;

            if (request == "PUT") {
                dealWithPut(data, identity, worker);
            } else if (request == "GET") {
                dealWithGet(data, identity, worker);
            } else if (request == "isAlive") {
                std::cout << id << " received isAlive request from broker." << std::endl;
                handleIsAliveRequest(identity, worker);
            } else {
                sendErrorMessage("Request operation not recognized, message sent: " + request, identity, std::move(worker));
            }
        }
    }
}

void Node::listenForIsAlive(zmq::context_t &context) {
    zmq::socket_t subscriber(context, ZMQ_SUB);
    subscriber.connect("tcp://localhost:5561");
    subscriber.setsockopt(ZMQ_SUBSCRIBE, "", 0);  // Subscribe to all messages

    while (true) {
        std::string brokerId = s_recv(subscriber);
        std::string message = s_recv(subscriber);

        if (message == "isAlive") {
            std::cout << id << " received isAlive request from broker " << brokerId << std::endl;

            zmq::socket_t reply(context, ZMQ_DEALER);
            reply.setsockopt(ZMQ_IDENTITY, id.c_str(), id.size());
            reply.connect("tcp://localhost:5560");

            s_sendmore(reply, brokerId);
            s_send(reply, std::string("isAlive"));
        }
        else if (message == "cartUpdate") {
            // Update the cart
            Utils::receiveEmptyFrame(subscriber);
            std::string cartData = s_recv(subscriber);
            ShoppingCart cart = Utils::parseCart(cartData);
            databaseHandler.save(cart);
        }
    }
}

void Node::handleIsAliveRequest(const std::string& brokerAddr, const std::unique_ptr<zmq::socket_t>& worker) const
{
    // Respond with an "isAlive" message to let the broker know the node is still alive
    //std::cout << id << " responding to isAlive request from broker." << std::endl;
    s_sendmore(*worker, brokerAddr);
    s_sendmore(*worker, std::string(""));
    s_send(*worker, std::string("isAlive"));
}

void Node::dealWithPut(const std::string& data, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker)
{

    const ShoppingCart newCart = Utils::parseCart(data);
    const std::string newCartId = newCart.getId(); // here because if i used newCart.getId() directly in the if statement it would replace the cart alraedy in the shoppingCarts set

    ShoppingCart cart = databaseHandler.load(newCartId);

    std::cout << "Cart id: " << cart.getId() << std::endl;

    if (cart.getId() == "nonexistent"){
        databaseHandler.save(newCart);
        s_sendmore(*worker, clientAddr);
        s_sendmore(*worker, std::string(""));
        s_sendmore(*worker, std::string("Cart added successfully"));
        s_sendmore(*worker, std::string(""));
        s_send(*worker, newCart.toString());
        std::cout << "Cart added successfully" << std::endl;
    } else {
        cart.merge(newCart.getItems());
        databaseHandler.save(cart);
        s_sendmore(*worker, clientAddr);
        s_sendmore(*worker, std::string(""));
        s_sendmore(*worker, std::string("Cart updated successfully"));
        s_sendmore(*worker, std::string(""));
        s_send(*worker, cart.toString());
        std::cout << "Cart updated successfully" << std::endl;
    }
    std::cout << " " << std::endl;
}


void Node::dealWithGet(const std::string &cartId, const std::string &clientAddr, const std::unique_ptr<zmq::socket_t> &worker) {
    ShoppingCart cart = databaseHandler.load(cartId);
    if (cart.getId() == "nonexistent") {
        sendErrorMessage("Cart " + cart.getId() + " not found", clientAddr, worker);
    }
    else{
        if (!clientAddr.empty()) {
            s_sendmore(*worker, clientAddr);  // Client identity
            s_sendmore(*worker, std::string(""));       // Empty frame
        }
        s_send(*worker, cart.toString()); // The cart
    }

}

void Node::sendErrorMessage(const std::string &message, const std::string &clientAddr, const std::unique_ptr<zmq::socket_t> &worker) {
    if (!clientAddr.empty()) {
        s_sendmore(*worker, clientAddr);  // Client identity
        s_sendmore(*worker, std::string(""));       // Empty frame
    }
    s_send(*worker, message);
}
