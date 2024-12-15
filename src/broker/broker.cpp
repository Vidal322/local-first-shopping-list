#include "broker.h"

#include <algorithm>
#include <iostream>
#include <stdexcept>

int Broker::port = 6000; // Initialize port number

Broker::Broker()
    : context(1),                      // Initialize ZeroMQ context with 1 I/O thread
      frontend(context, ZMQ_ROUTER),   // Initialize ROUTER socket for frontend
      backend(context, ZMQ_ROUTER),    // Initialize ROUTER socket for backend
      xpubSocket(context, ZMQ_PUB)     // Initialize PUB socket
      //xsubSocket(context, ZMQ_SUB)     // Initialize SUB socket NOT WORKING
{
    try {
        // Bind frontend and backend sockets
        frontend.bind("tcp://*:5559");
        backend.bind("tcp://*:5560");

        // Bind PUB and SUB sockets for isAlive messages
        xpubSocket.bind("tcp://*:5561");
        //xsubSocket.bind("tcp://*:5562"); // NOT WORKING

        std::cout << "Broker initialized and sockets bound successfully." << std::endl;
    }
    catch (const zmq::error_t& e) {
        std::cerr << "ZeroMQ initialization error: " << e.what() << std::endl;
        throw; // Re-throw to handle in the caller if necessary
    }
}

Broker::~Broker() {
    // Clean up dynamically allocated Node objects
    for (auto& pair : nodes) {
        delete pair.second;
    }
}

[[noreturn]] void Broker::start()
{
    zmq::pollitem_t items[] = {
        { static_cast<void*>(frontend), 0, ZMQ_POLLIN, 0 },
        { static_cast<void*>(backend), 0, ZMQ_POLLIN, 0 },
        { static_cast<void*>(xsubSocket), 0, ZMQ_POLLIN, 0 } // Add xSubSocket to poll items NOT WORKING
    };

    // Start the thread to check alive nodes
    std::thread(&Broker::check_alive_nodes, this).detach();

    while (true) {
        try {
            zmq::poll(items, 3, -1); // Blocking poll

            // Handle messages from clients
            if (items[0].revents & ZMQ_POLLIN) {
                std::cout << "Received message from frontend" << std::endl;
                std::string client_identity = s_recv(frontend);
                Utils::receiveEmptyFrame(frontend);
                std::string request = s_recv(frontend);
                std::cout << "Request: " << request << std::endl;
                Utils::receiveEmptyFrame(frontend);
                std::string cartId = s_recv(frontend);
                std::vector<std::string> worker_identity; // this vector will contain first the worker and then the ports that this worker should replicate to

                // Choose worker based on consistent hashing
                if (request == "PUT") { // get id from the cart string
                    std::regex id_regex(R"(\bId:\s+([^\s\)]+)\))");
                    std::smatch match;

                    if (std::regex_search(cartId, match, id_regex)) {
                        std::string extracted_id = match[1];
                        extracted_id.erase(std::remove(extracted_id.begin(), extracted_id.end(), ' '), extracted_id.end());

                        worker_identity = choose_worker_and_replicas(extracted_id);

                    } else {
                        std::cerr << "Failed to extract ID from cartId: " << cartId << std::endl;
                    }
                }
                else {
                    worker_identity = choose_worker_and_replicas(cartId);
                }

                // Forward the request to the chosen worker
                s_sendmore(backend, worker_identity[0]);
                s_sendmore(backend, std::string("")); // Empty delimiter
                s_sendmore(backend, client_identity);  // Include client identity for routing back
                s_sendmore(backend, std::string("")); // Empty delimiter
                s_sendmore(backend, request);
                s_sendmore(backend, std::string("")); // Empty delimiter
                s_sendmore(backend, cartId);
                s_sendmore(backend, std::string("")); // Empty message
                for (size_t i = 1; i < worker_identity.size(); i++) {
                    s_sendmore(backend, worker_identity[i]);
                    s_sendmore(backend, std::string(""));
                }
                s_send(backend, std::string("END_PORTS")); // Empty message
            }

            // Handle messages from workers
            if (items[1].revents & ZMQ_POLLIN) {
                std::cout << "Received message from backend" << std::endl;
                std::string workerAddress = s_recv(backend);
                std::string clientAddress = s_recv(backend);

                //std::cout << "workerAddress: " << workerAddress << std::endl;
                //std::cout << "clientAddress: " << clientAddress << std::endl;

                // Check if it's a registration message
                if (clientAddress == "REGISTER") {
                    ++port;
                    s_sendmore(backend, workerAddress);
                    s_sendmore(backend, std::string(""));
                    s_send(backend, std::to_string(port));
                }
                else if (clientAddress == "BINDING_PORT") {
                    Utils::receiveEmptyFrame(backend);
                    std::string portReceived = s_recv(backend);
                    std::cout << "Registered worker: " << workerAddress << std::endl;
                    s_sendmore(backend, workerAddress);
                    s_sendmore(backend, std::string(""));
                    s_send(backend, std::string("RECEIVED_PORT"));
                    register_worker(workerAddress);
                    std::cout << "Worker " << workerAddress << " registered with port " << portReceived << std::endl;
                    workerPorts.insert(std::make_pair(workerAddress, portReceived));
                }
                else if(clientAddress == "isAlive") {
                    std::cout << "Received isAlive from node: " << workerAddress << std::endl;
                    last_alive_times[workerAddress] = std::chrono::steady_clock::now();
                }
                else if (clientAddress == "updateCart") {
                    Utils::receiveEmptyFrame(xsubSocket);
                    std::string cart = s_recv(xsubSocket);
                    s_sendmore(xpubSocket, workerAddress);
                    s_sendmore(xpubSocket, std::string("cartUpdate"));
                    s_sendmore(xpubSocket, std::string(""));
                    s_send(xpubSocket, cart);
                }
                else {
                    Utils::receiveEmptyFrame(backend);
                    std::string reply = s_recv(backend);
                    // Forward the reply to the client
                    s_sendmore(frontend, clientAddress);
                    s_sendmore(frontend, std::string("")); // Empty delimiter
                    s_send(frontend, reply);
                }
            }

            // Handle messages from nodes (isAlive check && replication) NOT WORKING
            //if (items[2].revents & ZMQ_POLLIN) {
            //    std::cout << "Received something for xSubSocket" << std::endl;
            //    handle_isAlive();
            //}
        }
        catch (const zmq::error_t& e) {
            std::cerr << "ZeroMQ error in poll loop: " << e.what() << std::endl;
            // Depending on the error, you might choose to break the loop or continue
        }
        catch (const std::exception& e) {
            std::cerr << "Exception in poll loop: " << e.what() << std::endl;
            // Handle other exceptions if necessary
        }
    }
}

void Broker::register_worker(const std::string& worker_identity) { // need to use locks to ensure data integrity
    std::lock_guard<std::mutex> lock(workerQueueMutex);
    // Remove worker if already registered to avoid duplicates
    workerQueue.erase(std::remove(workerQueue.begin(), workerQueue.end(), worker_identity), workerQueue.end());
    workerQueue.push_back(worker_identity);
    std::cout << "Worker " << worker_identity << " added to the worker queue." << std::endl;
}

std::vector<std::string> Broker::choose_worker_and_replicas(const std::string& cartId) {
    std::lock_guard<std::mutex> lock(workerQueueMutex); //TODO this lock maybe is slowing down the system, since this function is called a lot, need to test
    if (workerQueue.empty()) {
        throw std::runtime_error("No workers available for assignment");
    }

    // Convert cartId to a hash value
    unsigned long long hash = Utils::hex_str_to_bin_str(cartId);
    if (hash >= MAX_ID) {
        throw std::out_of_range("Hash value exceeds maximum allowed ID.");
    }
    std::cout << "Hash: " << hash << std::endl;
    // Determine the worker index based on consistent hashing

    size_t workerIndex = (hash * workerQueue.size()) / MAX_ID;
    workerIndex = workerIndex % workerQueue.size(); // Ensure it wraps around

    int numReplicas = aliveNodes / 2; // TODO Change the workerQueue.size() to the number of nodes that still are alive
    std::vector<std::string> toReturn = {};

    workerIndex = getNextAliveNode(workerIndex); //gets the first node that is alive including the worker

    std::cout << "Worker index: " << workerIndex << std::endl;

    toReturn.push_back(workerQueue[workerIndex]);

    while (numReplicas) { //TODO same here, need to check if the node is alive
        workerIndex = (workerIndex + 1);
        if (workerIndex == workerQueue.size()) {
            workerIndex = 0; // Wrap around
        }
        toReturn.push_back(workerPorts[workerQueue[workerIndex]]); // Add the port to the vector, corresponding to the worker
        numReplicas--;
    }
    return toReturn;
}

void Broker::handle_isAlive() { //NOT WORKING
    try {
        std::string node_identity = s_recv(xsubSocket);
        std::string message = s_recv(xsubSocket);

        if (message == "isAlive") {
            std::cout << "Received isAlive from node: " << node_identity << std::endl;
            last_alive_times[node_identity] = std::chrono::steady_clock::now();
        }
        else if (message == "updateCart") {
            Utils::receiveEmptyFrame(xsubSocket);
            std::string cart = s_recv(xsubSocket);
            s_sendmore(xpubSocket, node_identity);
            s_sendmore(xpubSocket, std::string("cartUpdate"));
            s_sendmore(xpubSocket, std::string(""));
            s_send(xpubSocket, cart);
        }
        else {
            std::cout << "Received unknown message from node " << node_identity << ": " << message << std::endl;
        }
    }
    catch (const zmq::error_t& e) {
        std::cerr << "ZeroMQ error in handle_isAlive: " << e.what() << std::endl;
    }
}

void Broker::check_alive_nodes() {
    while (true) {
        std::this_thread::sleep_for(std::chrono::seconds(10));  // Check every 10 seconds

        std::lock_guard<std::mutex> lock(workerQueueMutex);
        aliveNodes = 0;

        for (auto it = last_alive_times.begin(); it != last_alive_times.end(); ) {
            const std::string& node_identity = it->first;
            auto last_alive_time = it->second;

            // If more than 20 seconds have passed since the last "isAlive" message, consider the node dead
            auto now = std::chrono::steady_clock::now();
            if (now - last_alive_time > std::chrono::seconds(20)) {
                std::cout << "Node " << node_identity << " is considered dead (no isAlive received in 20 seconds)" << std::endl;
                // Remove the node from the ring
                //remove_node(node_identity);
                //it = last_alive_times.erase(it); // Remove from last_alive_times
            }
            else {
                ++aliveNodes;
                ++it;
            }
        }

        std::cout << aliveNodes << " nodes are alive." << std::endl;

        // Send "isAlive" request to all remaining nodes
        for (const auto& node_identity : workerQueue) { // Iterate over workerQueue for active nodes
            send_isAlive_request(node_identity);
        }
    }
}

void Broker::replicateCart(const std::string &cart, const std::string &node_identity) {
    s_sendmore(xpubSocket, node_identity);
    s_sendmore(xpubSocket, std::string("cartUpdate"));
    s_sendmore(xpubSocket, std::string(""));
    s_send(xpubSocket, cart);
}


void Broker::send_isAlive_request(const std::string& node_identity) {
    try {
        // Send the node identity as a topic/message pair
        // Typically, PUB/SUB uses topics; here we use node_identity as a topic
        s_sendmore(xpubSocket, node_identity);  // Topic
        s_send(xpubSocket, std::string("isAlive"));     // Message
        //std::cout << "Sent isAlive request to node: " << node_identity << std::endl;
    }
    catch (const zmq::error_t& e) {
        std::cerr << "ZeroMQ error in send_isAlive_request: " << e.what() << std::endl;
    }
}

void Broker::remove_node(const std::string& node_identity) {
    std::lock_guard<std::mutex> lock(workerQueueMutex); // Lock to ensure thread safety

    // Remove the node from the worker queue
    auto it = std::find(workerQueue.begin(), workerQueue.end(), node_identity);
    if (it != workerQueue.end()) {
        workerQueue.erase(it);  // Remove the node from the worker queue
        std::cout << "Node " << node_identity << " removed from the worker queue." << std::endl;
    } else {
        std::cout << "Node " << node_identity << " not found in the worker queue." << std::endl;
    }

    // Remove from last_alive_times (already handled in check_alive_nodes)

    // Remove from nodes map and clean up
    auto node_it = nodes.find(node_identity);
    if (node_it != nodes.end()) {
        delete node_it->second; // Clean up the dynamically allocated Node
        nodes.erase(node_it);
        std::cout << "Node " << node_identity << " removed from nodes map." << std::endl;
    }

    // Recalculate consistent hashing ranges
    if (!workerQueue.empty()) {
        sizeNode = MAX_ID / workerQueue.size(); // Redistribute hash ranges
        std::cout << "Updated consistent hashing range. Each node now handles "
                  << sizeNode << " hash values." << std::endl;
    }
    else {
        sizeNode = 0;
        std::cout << "No workers available. Consistent hashing range reset." << std::endl;
    }
}

int Broker::getNextAliveNode(int workerIndex) {
    std::lock_guard<std::mutex> lock(workerQueueMutex);
    auto begin = std::chrono::steady_clock::now();

    while (true) { // Loop until we find an alive node

        auto now = std::chrono::steady_clock::now(); // Check the time elapsed
        if (now - begin > std::chrono::seconds(10)) {
            throw std::runtime_error("No alive nodes found");
        }

        if (last_alive_times[workerQueue[workerIndex]] > now - std::chrono::seconds(20)) { // Check if the node gave a sign of life in the last 20 seconds
            return workerIndex;
        }
        workerIndex = (workerIndex + 1) % workerQueue.size(); // Wrap around the workerQueue
    }
}
