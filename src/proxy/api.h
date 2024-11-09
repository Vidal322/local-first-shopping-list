// src/proxy/api.h
#ifndef API_H
#define API_H

#include <zmq.hpp>
#include <string>

// Declare the functions here
void push_to_queue(zmq::socket_t& socket, const std::string& message);
void start_rest_api(zmq::socket_t& socket);

#endif // API_H
