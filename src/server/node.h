#ifndef NODE
#define NODE

#include <iostream>
#include <queue>
#include <utility>
#include "../shopping_cart/shoppingCart.h"
#include "../utils/zhelpers.hpp"

class Node {
  public:
    explicit Node(int id);
    ~Node();
    int getId();
    zmq::socket_t& getSocket();
    void setId(int id);
    std::string readQueue();
    void writeQueue(const std::string& message);
    [[noreturn]] void connect();
  private:
    int id;
    std::queue<std::string> queue;
    zmq::socket_t socket;
};

#endif
