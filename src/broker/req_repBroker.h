//
// Created by Bernardo on 13/11/2024.
//

#ifndef G11_REQ_REPBROKER_H
#define G11_REQ_REPBROKER_H

#include "../utils/zhelpers.hpp"
#include <thread>
#include <queue>
#include <iostream>

class ReqRepBroker{
public:
    ReqRepBroker();
    int Init();
};

#endif //G11_REQ_REPBROKER_H
