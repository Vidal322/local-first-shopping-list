#include "client.h"

#include <databaseHandler.h>
#include <utility>

Client::Client() {
    this->clientId = Utils::generateUniqueId();
}

Client::Client(std::string id) {
    this->clientId = std::move(id);
}

zmq::socket_t Client::connect(zmq::context_t &context) {
    zmq::socket_t client(context, ZMQ_REQ);
    const std::string identity = "Client-" + this->clientId;
    client.setsockopt(ZMQ_IDENTITY, identity.c_str(), identity.size());
    client.connect("tcp://localhost:5559");

    return client;
}


void Client::get(const std::string& cartID) {
    zmq::context_t context(1);
    zmq::socket_t client = connect(context);
    std::string operation = "GET";
    std::cout << "Cart ID: " << cartID << std::endl;
    for (int i=0; i < 3; i++) {
        s_sendmore(client, operation);
        s_sendmore(client, std::string(""));
        s_send(client, cartID);
        std::string reply = s_recv(client);
        if (reply.rfind("ShoppingCart", 0) == 0){ //checks if first characters are ShoppingCart (As it is supposed to be, unless an error is sent)
            currentCart = Utils::parseCart(reply);
            std::cout << "Received Cart ID: " << currentCart.getId() << std::endl;
            saveCurrentCartToLocal();
            break;
        }
        std::cout << reply << std::endl;
    }
    client.close();
}

void Client::put(const ShoppingCart& cart) {
    zmq::context_t context(1);
    zmq::socket_t client = connect(context);
    std::string operation = "PUT";
    s_sendmore(client, operation);
    s_sendmore(client, std::string(""));
    std::string cartString = cart.toString();
    s_send(client, cartString);
    std::string reply = s_recv(client);
    std::cout << "Client " << clientId << " received: " << reply << std::endl;
    client.close();
}

void Client::saveCurrentCartToLocal() {
    DatabaseHandler::saveLocally(currentCart);
}

void Client::loadCartFromLocal(const std::string& cartID) {
    currentCart = DatabaseHandler::loadLocally(cartID);
}

void Client::addItem(Item *item) {
    currentCart.addItem(std::move(item));
}

void Client::removeItem(Item *item) {
    currentCart.removeItem(std::move(item));
}


