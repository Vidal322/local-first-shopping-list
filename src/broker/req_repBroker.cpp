#include "req_repBroker.h"

#include <mutex>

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
        zmq::poll(items, 2, -1);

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
    }
}

void ReqRepBroker::register_worker(const std::string& worker_identity) { // need to use locks to ensure data integrity
    workerQueue.erase(std::remove(workerQueue.begin(), workerQueue.end(), worker_identity), workerQueue.end()); // remove worker if already registered
    workerQueue.insert(worker_identity);
}

std::string ReqRepBroker::choose_worker(std::string cartId) {
    if (workerQueue.empty()) {
        throw std::runtime_error("No workers available for assignment");
    }
    unsigned long long hash = Utils::hex_str_to_bin_str(cartId);
    assert(hash < MAX_ID);
    auto it = workerQueue.begin();
    std::advance(it, hash * workerQueue.size() / MAX_ID);
    return *it;
}