#ifndef G11_NODE_H
#define G11_NODE_H

#include <iostream>
#include <queue>
#include <unordered_set>
#include "../shopping_cart/shoppingCart.h"
#include "../utils/zhelpers.hpp"

class Node {
public:
    explicit Node(int id);
    std::string getId() const;
    void addShoppingCart(ShoppingCart& cart);
    std::string readQueue();
    void writeQueue(const std::string& message);
    [[noreturn]] void start();
    void dealWithPut(const std::string& message, const std::string& clientAddr, zmq::socket_t& worker);
    void dealWithGet(const std::string& message, const std::string& clientAddr, zmq::socket_t& worker);
    void sendErrorMessage(const std::string& message, const std::string& clientAddr, zmq::socket_t& worker);
private:
    std::string id;
    std::unordered_set<ShoppingCart> shoppingCarts;
    std::queue<std::string> queue;
    ShoppingCart getShoppingCart(const std::string& cartID);
};

#endif // G11_NODE_H