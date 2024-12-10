#ifndef BROKER_H
#define BROKER_H

#include "../utils/zhelpers.hpp"
#include <thread>
#include <chrono>
#include <mutex>

#include "../server/node.h"

#define MAX_ID 18446744073709551615 // 2^64 - 1

class Broker {
public:
    Broker();
    [[noreturn]] void start();
    void register_worker(const std::string& worker_identity);
    std::string choose_worker(std::string cartId);

    void handle_isAlive();
    void check_alive_nodes();  // Periodic check for node status
    void send_isAlive_request(int node_identity);


private:
    std::unordered_map<int, Node*> nodes;
    long long int sizeNode; // the range that each id covers
    std::vector<std::string> workerQueue;
    std::mutex workerQueueMutex; // to use with the workerQueue, to lock it when adding or removing workers
    size_t currentWorkerIndex = 0;

    zmq::socket_t xpubSocket;  // XPUB socket for handling "isAlive" messages from server nodes
    zmq::socket_t xsubSocket;  // XSUB socket for handling communication with server nodes

    std::unordered_map<std::string, std::chrono::steady_clock::time_point> last_alive_times;
};

#endif // BROKER_H