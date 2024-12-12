#ifndef G11_REQ_REPBROKER_H
#define G11_REQ_REPBROKER_H

#include "../utils/zhelpers.hpp"
#include <thread>
#include <queue>
#include <iostream>
#include <map>
#include <mutex>
#include <set>

#include "../server/node.h"

#define MAX_ID 18446744073709551615 // 2^64 - 1

class ReqRepBroker {
public:
    ReqRepBroker();
    [[noreturn]] void start();
    void register_worker(const std::string& worker_identity);
    std::string choose_worker(std::string cartId);

private:
    long long int sizeNode; // the range that each id covers
    std::set<std::string> workerQueue;
    std::mutex workerQueueMutex; // to use with the workerQueue, to lock it when adding or removing workers
    size_t currentWorkerIndex = 0;
    std::unordered_map<std::string, std::string> workerPorts; // to store the ports of the workers, for replication purposes
};

#endif // G11_REQ_REPBROKER_H