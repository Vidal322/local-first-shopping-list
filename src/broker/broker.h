#ifndef BROKER_H
#define BROKER_H

#include "../utils/zhelpers.hpp"
#include <thread>
#include <chrono>
#include <mutex>
#include <unordered_map>
#include <vector>
#include <string>
#include "../server/node.h"

#define MAX_ID 18446744073709551615ULL // 2^64 - 1

class Broker {
public:
    Broker();
    ~Broker(); // Destructor to clean up resources
    [[noreturn]] void start();
    void register_worker(const std::string& worker_identity);
    std::vector<std::string> choose_worker_and_replicas(const std::string& cartId);

    void handle_isAlive();
    void check_alive_nodes();  // Periodic check for node status
    void send_isAlive_request();
    void replicateCart(const std::string& cart, const std::string& node_identity);
    void remove_node(const std::string& node_identity);

private:
    static int port;
    std::unordered_map<std::string, Node*> nodes; // Changed key to std::string for consistency
    unsigned long long sizeNode = 0; // the range that each id covers
    std::vector<std::string> workerQueue;
    std::mutex workerQueueMutex; // to use with the workerQueue, to lock it when adding or removing workers
    size_t currentWorkerIndex = 0;

    zmq::context_t context;       // Shared ZeroMQ context
    zmq::socket_t frontend;      // ROUTER socket facing clients
    zmq::socket_t backend;       // ROUTER socket facing workers
    zmq::socket_t xpubSocket;    // PUB socket for sending isAlive requests
    zmq::socket_t xsubSocket;    // SUB socket for receiving isAlive messages
    zmq::socket_t backend2;       // ROUTER socket facing workers heartbeat

    std::unordered_map<std::string, std::string> workerPorts;
    std::unordered_map<std::string, std::chrono::steady_clock::time_point> last_alive_times;

    int aliveNodes;
    int getNextAliveNode(int workerIndex);
};

#endif // BROKER_H
