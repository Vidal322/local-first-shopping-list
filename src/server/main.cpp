#include <iostream>
#include <thread>
#include "server.cpp"

#define NODE_NUM 7

// void initServer(){
//     Server server(NODE_NUM);
//     while(1){ //neste ciclo, a cada x tempo, verifica se todos os nós estão ativos (é preciso ver melhor essa questão no amazon dynamo)

//     }
// }



int main() {
    Server server(NODE_NUM);
    std::cout << "Server initialized" << std::endl;
    while(1){ //neste ciclo, a cada x tempo, verifica se todos os nós estão ativos (é preciso ver melhor essa questão no amazon dynamo)

    }
    return 0;
}