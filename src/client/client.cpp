#include "client.h"

Client::Client() = default;

void Client::synchronizeCart(const std::string &message) {
    zmq::context_t context(1);

    zmq::socket_t requester(context, ZMQ_REQ);
    requester.connect("tcp://localhost:5559");

    for( int request = 0 ; request < 3 ; request++) {

        s_send (requester, message);
        std::string string = s_recv (requester, 1); //o 1 é para dar nao ficar preso no recv, no caso do server nao responder

        sleep(1);
    }


}
