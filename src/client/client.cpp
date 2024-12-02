#include "client.h"

Client::Client() = default;

ShoppingCart Client::get(const std::string &key) {
    zmq::context_t context(1);

    zmq::socket_t requester(context, ZMQ_REQ);
    requester.connect("tcp://localhost:5559");
    std::string operation;

    for( int request = 0 ; request < 3 ; request++) {

        s_sendmore(requester, operation);
        s_send (requester, key);
        std::string string = s_recv (requester, 1); //o 1 é para dar nao ficar preso no recv, no caso do server nao responder

        sleep(2);
    }
    throw std::exception();
}
