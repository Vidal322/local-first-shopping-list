#include "node.h"
#include "server.h"

#define NODE_NUM 7

// void initServer(){
//     Server server(NODE_NUM);
//     while(1){ //neste ciclo, a cada x tempo, verifica se todos os nós estão ativos (é preciso ver melhor essa questão no amazon dynamo)

//     }
// }



int main() {
    Server server(7);
    for (auto node: server.getNodes()) {
        node->connect();
    }
    return 0;
}