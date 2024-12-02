#ifndef NODE
#define NODE

#include <iostream>
#include <queue>
#include <utility>
#include "../shopping_cart/shoppingCart.h"
#include "../utils/zhelpers.hpp"

class Node {
  public:
    explicit Node(unsigned long long id);
    ~Node();
    unsigned long long getId();
    zmq::socket_t& getSocket();
    void setId(unsigned long long id);
    std::string readQueue();
    void writeQueue(const std::string& message);
    void connect();
  private:
    unsigned long long id;
    std::queue<std::string> queue;
    zmq::socket_t socket;
};

#endif
