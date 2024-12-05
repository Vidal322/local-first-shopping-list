#include <databaseHandler.h>

#include "node.h"
#include "server.h"
#include "../utils/databaseHandler.h"
#include <thread>

#define NODE_NUM 7

// void initServer(){
//     Server server(NODE_NUM);
//     while(1){ //neste ciclo, a cada x tempo, verifica se todos os nós estão ativos (é preciso ver melhor essa questão no amazon dynamo)

//     }
// }

using namespace std;

int main() {
    // Start worker nodes
    Node node1(1);
    ShoppingCart cart1;
    DatabaseHandler::saveCartonServer(cart1, node1.getId());
    std::thread workerThread1([&node1]() { node1.start(); });

    workerThread1.join();
}