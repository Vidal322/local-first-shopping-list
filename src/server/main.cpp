#include <databaseHandler.h>

#include "node.h"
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
    int nodeNum = NODE_NUM;
    if (argc > 1) {
        nodeNum = atoi(argv[1]);
    }
    cout << "Node number: " << nodeNum << endl;
    for (int i = 0; i < nodeNum; i++) {
        workerThreads.emplace_back([i]() {
            Node* node = new Node(i+1);
            std::string port = std::to_string(6000 + i);
            node->start(port);
        });
    }

    for (auto& thread : workerThreads) {
        thread.join();
    }

    return 0;
}