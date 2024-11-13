#include "client.h"

int main() {
    Client client;
    client.SendToBroker("Hello");
    return 0;
}