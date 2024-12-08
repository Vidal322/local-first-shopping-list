#ifndef G11_NODE_H
#define G11_NODE_H

#include <iostream>
#include <queue>
#include <unordered_set>
#include "../shopping_cart/shoppingCart.h"
#include "../utils/zhelpers.hpp"
#include "../utils/databaseHandler.h"

class Node {
public:
    explicit Node(int id);
    std::string getId() const;
    [[noreturn]] void start();
    [[noreturn]] void listenForReplicas();

private:
    const std::string id;
    DatabaseHandler databaseHandler;
    void defineDatabaseHandler();
    std::unique_ptr<zmq::socket_t> connect(zmq::context_t& context) const;
    void dealWithPut(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker);
    void dealWithGet(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker);
    void sendErrorMessage(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker);
};

#endif // G11_NODE_H