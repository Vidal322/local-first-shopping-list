#ifndef SERVER
#define SERVER

#include <unordered_set>
#include <random>
#include <algorithm>
#include <iostream>
#include <thread>
#include "node.h"

#define MAX_ID 18446744073709551615 // 2^64 - 1

class Server{
  public:
    explicit Server(int nodeCount);
    std::unordered_set<Node*> getNodes();

  private:
    std::unordered_set<Node*> nodeList;
    int nodeCount;
};


#endif
