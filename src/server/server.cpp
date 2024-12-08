#include "server.h"

Server::Server(int nodeCount){
    std::vector<std::thread> workerThreads;
    for (int i = 0; i < nodeCount; i++) {
        Node* node = new Node(i);
        workerThreads.emplace_back([&node]() { node->start(); });
        nodeList.insert(node);
    }
}

std::unordered_set<Node*> Server::getNodes(){
  	return nodeList;
}