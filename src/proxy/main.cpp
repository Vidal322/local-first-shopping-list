#include "api.h"
#include <zmq.hpp>
#include <iostream>

int main() {
    try {
        // Initialize ZMQ context
        zmq::context_t context(1);
        
        // Create a ZMQ socket for pushing messages to server nodes
        zmq::socket_t socket(context, ZMQ_PUSH);
        socket.bind("tcp://*:5555");  // Bind to port 5555 for outgoing messages
        
        std::cout << "Proxy server started. REST API is running on http://localhost:18080\n";
        
        // Start the REST API server, passing the ZMQ socket as a parameter
        start_rest_api(socket);
        
    } catch (const zmq::error_t& e) {
        std::cerr << "ZMQ Error: " << e.what() << '\n';
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    
    return 0;
}