// src/proxy/api.h
#ifndef API_H
#define API_H

#include <crow.h>
#include <zmq.hpp>
#include <string>
#include <iostream>


void push_to_queue(zmq::socket_t& socket, const std::string& message);
void start_rest_api(zmq::socket_t& socket);

#endif // API_H
