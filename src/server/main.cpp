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

int main(int argc, char* argv[]) {
    // Start worker nodes
    std::vector<std::thread> workerThreads;
    std::vector <Node*> nodeList;
    int initialPort = 6000;
    for (int i = 0; i < NODE_NUM; i++) {
        Node* node = new Node(i+1);
        int port = initialPort + i;
        workerThreads.emplace_back([&node, port]() { node->start(std::to_string(port)); });
    }
}