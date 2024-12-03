//
// Created by Bernardo on 13/11/2024.
//

#ifndef G11_REQ_REPBROKER_H
#define G11_REQ_REPBROKER_H

#include "../utils/zhelpers.hpp"
#include <thread>
#include <queue>
#include <iostream>
#include <map>
#include "../server/node.h"

#define MAX_ID 18446744073709551615 // 2^64 - 1

class ReqRepBroker{
public:
    ReqRepBroker();
    int init();
    Node* getNode(int idShoppingCart);
    Node* decideNode(unsigned long long idShoppingCart);
private:
    std::unordered_map<int, Node*> nodes;
    long long int sizeNode; // the range that each id covers
};

#endif //G11_REQ_REPBROKER_H
