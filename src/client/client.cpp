#include "client.h"

Client::Client(int id) {
    this->clientId = id;
    this->cart = ShoppingCart();
}

std::string Client::getCardId() {
    return this->cart.getId();
}

zmq::socket_t& Client::connect() {
    zmq::context_t context(1);
    zmq::socket_t client(context, ZMQ_REQ);
    const std::string identity = "Client-" + Utils::generateUniqueId();
    client.setsockopt(ZMQ_IDENTITY, identity.c_str(), identity.size());
    client.connect("tcp://localhost:5559");

    return client;
}

void Client::disconnect(zmq::socket_t& client) {
    client.close();
}


void Client::get(const std::string& cartID) {
    zmq::socket_t& client = connect();
    std::cout << "Connected to server" << std::endl;
    for (int i=0; i < 3; i++) {
        s_send(client, cartID);
        std::string reply = s_recv(client);
        std::cout << "Client " << clientId << " received: " << reply << std::endl;
    }
    client.close();
}