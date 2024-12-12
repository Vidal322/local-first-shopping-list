#include <req_repBroker.h>

#include "broker.h"
#include <thread>

int main() {
    ReqRepBroker broker;
    broker.start();

    return 0;
}
