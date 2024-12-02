#include "server.h"

Server::Server(int nodeCount){
    this->nodeCount = nodeCount;
    unsigned long long range = MAX_ID/nodeCount;
    for(int i=0; i<nodeCount; i++){
        nodeList.insert(new Node(range*i));
    }
}