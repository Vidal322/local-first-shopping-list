#include "node.h"

#include <utility>

Node::Node(unsigned long long id) {
    this->id = id;
    this->queue = std::queue<std::string>();
    this->socket = zmq::socket_t();
}

unsigned long long Node::getId() {
    return this->id;
}

zmq::socket_t& Node::getSocket() {
    return this->socket;
}

void Node::setId(unsigned long long id) { //to use this when id need to adjust because other nodes failed
    this->id = id;
}


std::string Node::readQueue(){
    std::string message = queue.front();
    queue.pop();
    return message;
}

void Node::writeQueue(const std::string& message){
    queue.push(message);
}




[[noreturn]] void Node::connect() {
    zmq::context_t context(1);
    socket = zmq::socket_t(context, ZMQ_REP);
    socket.connect("tcp://localhost:5560");
    while (true) {
        //  Wait for next request from client
        std::string string = s_recv(socket);
        std::cout << "Received message: " << string << std::endl;
        // Do some 'work'
        sleep(1);
        writeQueue(string);
        //  Send reply back to client
        s_send(socket, std::to_string(this->queue.size()));
    }
}