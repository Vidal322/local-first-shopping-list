#include "client.h"

Client::Client() {
    this->clientId = Utils::generateUniqueId();
}

Client::Client(std::string id) {
    this->clientId = id;
}

zmq::socket_t Client::connect(zmq::context_t &context) {
    zmq::socket_t client(context, ZMQ_REQ);
    const std::string identity = "Client-" + Utils::generateUniqueId();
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
        std::cout << "Client " << clientId << " received: " << reply << std::endl;
    }
    client.close();
}

void Client::put(const ShoppingCart& cart) {
    zmq::context_t context(1);
    zmq::socket_t client(context, ZMQ_REQ);
    const std::string identity = "Client-" + Utils::generateUniqueId();
    client.setsockopt(ZMQ_IDENTITY, identity.c_str(), identity.size());
    client.connect("tcp://localhost:5559");

    std::cout << "Connected to server" << std::endl;

    std::string cartString = cart.toString();
    std::cout << "Client " << clientId << " sending: " << cart.getId() << std::endl;
    s_send(client, std::string("PUT") + cartString);
    std::string reply = s_recv(client);
    std::cout << "Client " << clientId << " received: " << reply << std::endl;
    client.close();
}