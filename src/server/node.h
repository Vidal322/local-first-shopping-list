#ifndef G11_NODE_H
#define G11_NODE_H

#include <iostream>
#include <queue>
#include "../shopping_cart/shoppingCart.h"
#include "../utils/zhelpers.hpp"
#include "../utils/databaseHandler.h"

class Node {
public:
    explicit Node(int id);

    std::string getId() const;
    void addShoppingCart(ShoppingCart& cart);
    std::string readQueue();
    void writeQueue(const std::string& message);
    [[noreturn]] void start(bool freeze = false);
    void listenForIsAlive(zmq::context_t& context, const std::unique_ptr<zmq::socket_t>& worker, bool freeze);
    void listenForReplication(zmq::context_t& context, const std::string& port) const;
    void handleIsAliveRequest(const std::string& brokerAddr, const std::unique_ptr<zmq::socket_t>& worker) const;
private:
    const std::string id;
    std::mutex databaseMutex;
    DatabaseHandler databaseHandler;
    zmq::context_t context;


    void defineDatabaseHandler();
    std::unique_ptr<zmq::socket_t> connect(zmq::context_t& context) const;
    void dealWithPut(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker, const std::vector<std::string>& ports);
    void sendReplication(const std::string& cart, const std::vector<std::string>& ports);
    void dealWithGet(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker, const std::vector<std::string>& ports);
    static void sendErrorMessage(const std::string& message, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker);
};

#endif // G11_NODE_H