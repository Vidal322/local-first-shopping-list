#include "broker.h"

#include <mutex>
#include <utility>

Broker::Broker() {}

[[noreturn]] void Broker::start()
{
    zmq::context_t context(1);

    //  Socket facing clients
    zmq::socket_t frontend (context, ZMQ_ROUTER);
    frontend.bind("tcp://*:5559");

    //  Socket facing services
    zmq::socket_t backend (context, ZMQ_ROUTER);
    backend.bind("tcp://*:5560");

    //  Socket for handling server node isAlive messages
    xpubSocket.bind("tcp://*:5561");
    xsubSocket.bind("tcp://*:5562");


    zmq::pollitem_t items[] = {
        {frontend, 0, ZMQ_POLLIN, 0},
        {backend, 0, ZMQ_POLLIN, 0},
        {xsubSocket, 0, ZMQ_POLLIN, 0}  // Monitor "isAlive" messages from nodes
    };

    std::thread(&Broker::check_alive_nodes, this).detach();

    while (true) {
        zmq::poll(items, 3, -1);

        // Handle messages from clients
        if (items[0].revents & ZMQ_POLLIN) {
            // Read client message
            std::cout <<  "Received message from frontend" << std::endl;
            std::string client_identity = s_recv(frontend);
            Utils::receiveEmptyFrame(frontend);
            std::string request = s_recv(frontend);
            std::cout << request  << std::endl;
            Utils::receiveEmptyFrame(frontend);
            std::string cartId = s_recv(frontend);

            //choose worker from algorithm
            std::string worker_identity;
            worker_identity = choose_worker(cartId);
            // Forward to the chosen worker

            s_sendmore(backend, worker_identity);
            s_sendmore(backend, std::string(""));
            s_sendmore(backend, client_identity);  // Include client identity for routing back
            s_sendmore(backend, std::string(""));
            s_sendmore(backend, request);
            s_sendmore(backend, std::string(""));
            s_send(backend, cartId);
        }

        // Handle messages from workers
        if (items[1].revents & ZMQ_POLLIN) {
            std::cout <<  "Received message from backend" << std::endl;
            std::string workerAdress = s_recv(backend);
            std::string clientAdress = s_recv(backend);
            // Forward reply to the client
            if (clientAdress == "REGISTER") { // special message for worker registration, no further reception needed
                // Register the worker
                register_worker(workerAdress);
                std::cout << "Registered worker: " << workerAdress << std::endl;
            }
            else {
                std::cout << "Received client address from worker:" + clientAdress << std::endl;
                Utils::receiveEmptyFrame(backend);
                std::string reply = s_recv(backend);
                s_sendmore(frontend, clientAdress);
                s_sendmore(frontend, std::string(""));
                s_send(frontend, reply);
            }
        }
        // Handle messages from nodes (isAlive check)
        if (items[2].revents & ZMQ_POLLIN) {
            handle_isAlive();
        }
    }
}

void Broker::register_worker(const std::string& worker_identity) { // need to use locks to ensure data integrity
    workerQueue.erase(std::remove(workerQueue.begin(), workerQueue.end(), worker_identity), workerQueue.end()); // remove worker if already registered
    workerQueue.push_back(worker_identity);
}

std::string Broker::choose_worker(std::string cartId) {
    if (workerQueue.empty()) {
        throw std::runtime_error("No workers available for assignment");
    }
    const unsigned long long hash = Utils::hex_str_to_bin_str(std::move(cartId));
    assert(hash < MAX_ID);
    return workerQueue[hash * workerQueue.size() / MAX_ID];
}



void Broker::handle_isAlive() {
    const std::string node_identity = s_recv(xsubSocket);

    if (const std::string message = s_recv(xsubSocket); message == "isAlive") {
        std::cout << "Received isAlive from node: " << node_identity << std::endl;
        last_alive_times[node_identity] = std::chrono::steady_clock::now();
    }
}

void Broker::check_alive_nodes() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(10));  // Check every 10 seconds

        for (const auto& node : last_alive_times) {
            const auto& node_identity = node.first;  // node_identity is int
            auto last_alive_time = node.second;

            // If more than 20 seconds have passed since the last "isAlive" message, consider the node dead
            if (std::chrono::steady_clock::now() - last_alive_time > std::chrono::seconds(20)) {
                std::cout << "Node " << node_identity << " is considered dead (no isAlive received in 20 seconds)" << std::endl;
                // TODO: remove node from ring
            }
        }

        // Send "isAlive" request to all nodes (if necessary)
        for (const auto& node : nodes) {
            send_isAlive_request(node.first);  // Pass the int directly as node identity
        }
    }
}

void Broker::send_isAlive_request(const int node_identity) {
    std::cout << "Sending isAlive request to node: " << node_identity << std::endl;
    // Convert the int to a string if needed for ZeroMQ messaging
    s_send(xpubSocket, std::to_string(node_identity));  // Send the node identity as a string
    s_send(xpubSocket, std::string("isAlive"));
}