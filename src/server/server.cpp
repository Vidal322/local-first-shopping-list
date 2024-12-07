#include "server.h"

Server::Server(int nodeCount){
    this->nodeCount = nodeCount;
    for(int i=0; i<nodeCount; i++){
        nodeList.insert(new Node(i));
    }
}

std::unordered_set<Node*> Server::getNodes(){
  	return nodeList;
}