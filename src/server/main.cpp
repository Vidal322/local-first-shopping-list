#include "node.h"
#include "server.h"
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
    Node node2(2);
    Node node3(3);
    Node node4(4);
    Node node5(5);
    Node node6(6);

    std::thread workerThread1([&node1]() { node1.start(); });
    std::thread workerThread2([&node2]() { node2.start(); });
    std::thread workerThread3([&node3]() { node3.start(); });
    std::thread workerThread4([&node4]() { node4.start(); });
    std::thread workerThread5([&node5]() { node5.start(); });
    std::thread workerThread6([&node6]() { node6.start(); });

    workerThread1.join();
    workerThread2.join();
    workerThread3.join();
    workerThread4.join();
    workerThread5.join();
    workerThread6.join();
}