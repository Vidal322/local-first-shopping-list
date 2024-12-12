#include "broker.h"
#include <thread>

int main() {
    Broker broker;

    // Run the broker in a separate thread
    std::thread brokerThread([&broker]() {
        broker.start();
    });

    brokerThread.join();

    return 0;
}
