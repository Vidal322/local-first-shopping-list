#include "req_repBroker.h"

int main(){
    // Start the broker
    ReqRepBroker broker;
    std::thread brokerThread([&broker]() { broker.start(); });

    brokerThread.join();

    return 0;
}
