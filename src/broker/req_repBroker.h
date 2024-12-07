#ifndef G11_REQ_REPBROKER_H
#define G11_REQ_REPBROKER_H

#include "../utils/zhelpers.hpp"
#include <thread>
#include <queue>
#include <iostream>
#include <map>
#include <mutex>

#include "../server/node.h"

#define MAX_ID 18446744073709551615 // 2^64 - 1

class ReqRepBroker {
public:
    ReqRepBroker();
    [[noreturn]] void start();
    void register_worker(const std::string& worker_identity);
    std::string choose_worker(std::string cartId);

private:
    std::unordered_map<int, Node*> nodes;
    long long int sizeNode; // the range that each id covers
    std::vector<std::string> workerQueue;
    std::mutex workerQueueMutex; // to use with the workerQueue, to lock it when adding or removing workers
    size_t currentWorkerIndex = 0;
};

#endif // G11_REQ_REPBROKER_H