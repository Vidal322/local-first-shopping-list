#ifndef SERVER
#define SERVER

#include <unordered_set>
#include <random>
#include <algorithm>
#include "node.cpp"

#define MAX_ID 18446744073709551615 // 2^64 - 1

class Server{
  public:
    Server(int nodeCount);

  private:
    std::unordered_set<Node*> nodeList;
    int nodeCount;
};


#endif
