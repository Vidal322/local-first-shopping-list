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
    [[noreturn]] void start(const std::string& port);
    [[noreturn]] void listenForReplicas(const std::string& port);
    void handleIsAliveRequest(const std::string& brokerAddr, const std::unique_ptr<zmq::socket_t>& worker) const;

private:
    const std::string id;
    std::mutex databaseMutex;
    DatabaseHandler databaseHandler;
    void defineDatabaseHandler();
    std::unique_ptr<zmq::socket_t> connect(zmq::context_t& context) const;
    void dealWithPut(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker);
    void dealWithGet(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker);
    static void sendErrorMessage(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker);
};

#endif // G11_NODE_H