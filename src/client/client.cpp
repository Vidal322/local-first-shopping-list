#include "client.h"

Client::Client(int id) {
    this->clientId = id;
    this->cart = ShoppingCart();
}

std::string Client::getCardId() {
    return this->cart.getId();
}

void Client::sendRequest(const std::string& message) {
    zmq::context_t context(1);

    // ROUTER socket to connect to the broker
    zmq::socket_t client(context, ZMQ_REQ);
    client.connect("tcp://localhost:5559");

    // Send the request
    s_send(client, "Client " + std::to_string(clientId) + ": " + message);
    std::cout << "Client " << clientId << " sent: " << message << std::endl;

    // Receive the response
    std::string reply = s_recv(client);
    std::cout << "Client " << clientId << " received: " << reply << std::endl;
}