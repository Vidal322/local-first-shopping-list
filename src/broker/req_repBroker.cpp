#include "req_repBroker.h"

ReqRepBroker::ReqRepBroker() {}

[[noreturn]] void ReqRepBroker::start() {
    zmq::context_t context(1);

    //  Socket facing clients
    zmq::socket_t frontend (context, ZMQ_ROUTER);
    frontend.bind("tcp://*:5559");

    //  Socket facing services
    zmq::socket_t backend (context, ZMQ_ROUTER);
    backend.bind("tcp://*:5560");

    zmq::pollitem_t items[] = {
            {frontend, 0, ZMQ_POLLIN, 0},
            {backend, 0, ZMQ_POLLIN, 0}
    };

    while (true) {
        std::cout << workerQueue.size() << " workers available" << std::endl;
        zmq::poll(items, 2, -1);

        // Handle messages from clients
        if (items[0].revents & ZMQ_POLLIN) {
            // Read client message
            std::cout << "handling client message" << std::endl;
            std::string client_identity = s_recv(frontend);
            Utils::receiveEmptyFrame(frontend);
            std::string request = s_recv(frontend);

            // Choose a worker
            std::string worker_identity = choose_worker();

            // Forward to the chosen worker
            s_sendmore(backend, worker_identity);
            s_sendmore(backend, std::string(""));
            s_sendmore(backend, client_identity);  // Include client identity for routing back
            s_sendmore(backend, std::string(""));
            s_send(backend, request);
        }

        // Handle messages from workers
        if (items[1].revents & ZMQ_POLLIN) {
            // Read worker response
            std::string worker_identity = s_recv(backend);
            Utils::receiveEmptyFrame(backend);
            std::string clientAdress = s_recv(backend);
            // Forward reply to the client
            if (clientAdress == "REGISTER") { // special message for worker registration, no further reception needed
                // Register the worker
                register_worker(worker_identity);
                std::cout << "Registered worker: " << worker_identity << std::endl;
            }
            else {
                Utils::receiveEmptyFrame(backend);
                std::string reply = s_recv(backend);
                s_sendmore(frontend, clientAdress);
                s_sendmore(frontend, std::string(""));
                s_send(frontend, reply);
            }
        }
    }
}

void ReqRepBroker::register_worker(const std::string& worker_identity) {
    workerQueue.push_back(worker_identity);
}

std::string ReqRepBroker::choose_worker() {
    if (workerQueue.empty()) {
        throw std::runtime_error("No workers available for assignment");
    }

    // Select the current worker in the round-robin order
    std::string selected_worker = workerQueue[0];

    // Update the index for the next selection
    //currentWorkerIndex = (currentWorkerIndex + 1) % workerQueue.size();

    return selected_worker;
}