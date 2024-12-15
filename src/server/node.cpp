#include "node.h"

#include <databaseHandler.h>
#include <chrono>
#include <thread>


Node::Node(int id)
        :   id("Worker-" + std::to_string(id)),
            databaseHandler("../src/server/database/Worker-" + std::to_string(id) + "/shoppingCart_"),
            context(1)
{}

std::string Node::getId() const{
    return this->id;
}

std::unique_ptr<zmq::socket_t> Node::connect(zmq::context_t &context) const {

    auto worker = std::make_unique<zmq::socket_t>(context, ZMQ_DEALER);
    // Set a unique identity for the worker
    std::string workerId = id;
    worker->setsockopt(ZMQ_IDENTITY, workerId.c_str(), workerId.size());
    worker->connect("tcp://localhost:5560");
    worker->setsockopt(ZMQ_RCVTIMEO, 5000); // Timeout of 5 seconds, for receiving the port, may be causing zmq error

    for (int i = 0; i < 3; i++) {
        try {
            std::this_thread::sleep_for(std::chrono::seconds(1));

            s_send(*worker, std::string("REGISTER"));

            std::cout << "Sending registration request" << std::endl;

            Utils::receiveEmptyFrame(*worker);

            const std::string port = s_recv(*worker);

            s_sendmore(*worker, std::string("BINDING_PORT"));
            s_sendmore(*worker, std::string(""));
            s_send(*worker, port);

            Utils::receiveEmptyFrame(*worker);
            std::string reply = s_recv(*worker);

            if (reply == "RECEIVED_PORT") {
                std::cout << "Port received successfully" << std::endl;
                worker->setsockopt(ZMQ_RCVTIMEO, -1); // Reset timeout to infinite
                // Create thread to listen for replication messages
                std::thread([this, &context, port]() {
                    this->listenForReplication(context, port);
                }).detach();
                return worker;
            }
        }
        catch (const zmq::error_t& e) {
            if (e.num() == EAGAIN) {
                std::cerr << "Timeout reached while waiting for response. Retrying..." << std::endl;
            } else {
                std::cerr << "ZeroMQ error: " << e.what() << std::endl;
            }
        }
        catch (const std::exception& e) {
            std::cerr << "Exception: " << e.what() << std::endl;
        }
    }
    return nullptr;
}

[[noreturn]] void Node::start() {
    auto worker = connect(context);
    if (worker == nullptr) {
        std::cerr << "Failed to connect to broker" << std::endl;
        return;
    }

    // Start listening to isAlive requests
    std::thread(&Node::listenForIsAlive, this, std::ref(context)).detach();

    zmq::pollitem_t items[] = {
        { *worker, 0, ZMQ_POLLIN, 0 }
    };
    while (true) {

        zmq::poll(items, 1, -1);

        if (items[0].revents & ZMQ_POLLIN) {
            // Process messages from the broker
            Utils::receiveEmptyFrame(*worker);
            std::string identity = s_recv(*worker);  // Client identity
            Utils::receiveEmptyFrame(*worker);       // Empty frame
            std::string request = s_recv(*worker);   // Actual request
            Utils::receiveEmptyFrame(*worker);  // Empty frame
            std::string data = s_recv(*worker); // cartId or cart, depending on the request
            Utils::receiveEmptyFrame(*worker);  // Empty frame
            std::vector <std::string> replicaPorts;
            std::string port = "";
            while (true) {
                port = s_recv(*worker);
                if (port == "END_PORTS") {
                    break;
                }
                replicaPorts.push_back(port);
                Utils::receiveEmptyFrame(*worker);  // Empty frame
            }
            if (request == "PUT") {
                dealWithPut(data, identity, worker, replicaPorts);
            } else if (request == "GET") {
                dealWithGet(data, identity, worker, replicaPorts);
            } else if (request == "isAlive") {
                handleIsAliveRequest(identity, worker);
            } else {
                sendErrorMessage("Request operation not recognized, message sent: " + request, identity, std::move(worker));
            }
        }
    }
}

void Node::listenForIsAlive(zmq::context_t &context) {
    zmq::socket_t subscriber(context, ZMQ_SUB);
    subscriber.connect("tcp://localhost:5561");
    subscriber.setsockopt(ZMQ_SUBSCRIBE, "", 0);  // Subscribe to all messages


    while (true) {
        std::string brokerId = s_recv(subscriber);
        std::string message = s_recv(subscriber);

        if (message == "isAlive") {
            //std::cout << id << " received isAlive request from broker " << brokerId << std::endl;

            zmq::socket_t reply(context, ZMQ_DEALER);
            reply.setsockopt(ZMQ_IDENTITY, id.c_str(), id.size());
            reply.connect("tcp://localhost:5560");

            s_sendmore(reply, brokerId);
            s_send(reply, std::string("isAlive"));
        }
        else if (message == "cartUpdate") {
            // Update the cart
            Utils::receiveEmptyFrame(subscriber);
            std::string cartData = s_recv(subscriber);
            ShoppingCart cart = Utils::parseCart(cartData);
            databaseHandler.save(cart);
        }
    }
}


void Node::listenForReplication(zmq::context_t& context, const std::string& port) const {
    auto listener = std::make_unique<zmq::socket_t>(context, ZMQ_ROUTER);
    listener->setsockopt(ZMQ_IDENTITY, port.c_str(), port.size());
    listener->bind("tcp://*:" + port);

    char endpoint[256]; // Buffer para armazenar o endereço
    size_t endpoint_size = sizeof(endpoint); // Tamanho do buffer
    listener->getsockopt(ZMQ_LAST_ENDPOINT, endpoint, &endpoint_size);
    std::cout << "Listening for replication messages on " << endpoint << std::endl;
    zmq::pollitem_t items[] = {
        { *listener, 0, ZMQ_POLLIN, 0 }
    };
    while (true) {
        zmq::poll(items, 1, -1);
        if (items[0].revents & ZMQ_POLLIN) {
            std::string workerId = s_recv(*listener);
            std::string message = s_recv(*listener);
            if (message == "GET_REPLICATION") { // The other node is asking for a cart
                Utils::receiveEmptyFrame(*listener);
                std::string cartId = s_recv(*listener);
                ShoppingCart cart = databaseHandler.load(cartId);

                s_sendmore(*listener, workerId);
                s_send(*listener, cart.toString());
            }
            else if (message == "PUT_REPLICATION") { // The other node is sending a cart
                Utils::receiveEmptyFrame(*listener);
                std::string cartData = s_recv(*listener);
                ShoppingCart cart = Utils::parseCart(cartData);
                ShoppingCart oldCart = databaseHandler.load(cart.getId());
                if (oldCart.getId() != "nonexistent") { // If the cart already exists, merge the items
                    oldCart.merge(cart.getItems());
                }
                databaseHandler.save(cart);

                s_sendmore(*listener, workerId);
                s_send(*listener, std::string("CART_SAVE_SUCCESS"));
            }
            else if (message == "REASSIGN_NODE") {
                // Reassign the node to a new port
                Utils::receiveEmptyFrame(*listener);
                std::string newPort = s_recv(*listener);
                listener->unbind("tcp://*:" + port);
                listener->bind("tcp://*:" + newPort);
                std::cout << "Node reassigned to port " << newPort << std::endl;
                s_sendmore (*listener, workerId);
                s_sendmore(*listener, id);
                s_sendmore(*listener, std::string(""));
                s_send(*listener, port);
            }
            else {
                std::cerr << "Received unknown message from node " << workerId << ": " << message << std::endl;
            }
        }
    }
}


void Node::handleIsAliveRequest(const std::string& brokerAddr, const std::unique_ptr<zmq::socket_t>& worker) const
{
    // Respond with an "isAlive" message to let the broker know the node is still alive
    //std::cout << id << " responding to isAlive request from broker." << std::endl;
    s_sendmore(*worker, brokerAddr);
    s_sendmore(*worker, std::string(""));
    s_send(*worker, std::string("isAlive"));
}

void Node::dealWithPut(const std::string& data, const std::string& clientAddr, const std::unique_ptr<zmq::socket_t> &worker, const std::vector<std::string>& ports)
{
    const ShoppingCart newCart = Utils::parseCart(data);
    const std::string newCartId = newCart.getId();

    ShoppingCart cart = databaseHandler.load(newCartId);

    std::cout << "Cart id: " << cart.getId() << std::endl;

    if (cart.getId() == "nonexistent"){
        databaseHandler.save(newCart);
        s_sendmore(*worker, clientAddr);
        s_sendmore(*worker, std::string(""));
        s_send(*worker, std::string("Cart added successfully"));
        std::cout << "Cart added successfully" << std::endl;
    } else {
        cart.merge(newCart.getItems());
        databaseHandler.save(cart);
        s_sendmore(*worker, clientAddr);
        s_sendmore(*worker, std::string(""));
        s_send(*worker, std::string("Cart updated successfully"));
        std::cout << "Cart updated successfully" << std::endl;
    }
    std::thread([this, newCartStr = newCart.toString(), ports = std::move(ports)]() mutable { this->sendReplication(newCartStr, ports);} ).detach();
}

void Node::sendReplication(const std::string &cart, const std::vector<std::string>& ports) {
    for (const auto& port : ports) {
        try {
            std::cout << "Replicating cart to port " << port << std::endl;
            // Create a socket to connect to the node
            zmq::socket_t socket(context, ZMQ_DEALER);
            socket.setsockopt(ZMQ_RCVTIMEO, 3000); // Timeout of 3 seconds

            socket.connect("tcp://localhost:" + port);

            s_sendmore(socket, std::string("PUT_REPLICATION"));
            s_sendmore(socket, std::string(""));
            s_send(socket, cart);

            std::string reply = s_recv(socket);
            std::cout << "Received from " << port << ": " << reply << std::endl;

            socket.close();
        } catch (const zmq::error_t& e) {
            std::cerr << "Error connecting to port " << port << ": " << e.what() << std::endl;
        }
    }
}


void Node::dealWithGet(const std::string &cartId, const std::string &clientAddr, const std::unique_ptr<zmq::socket_t> &worker, const std::vector<std::string>& ports) {
    ShoppingCart cart = databaseHandler.load(cartId);
    std::mutex cartLock;
    std::vector<std::thread> threads;
    for (const auto& port : ports) {
        threads.emplace_back([&cart, &cartLock, &cartId, port, this]() {
            try {
                // Criar uma socket para se conectar ao node
                zmq::socket_t socket(context, ZMQ_DEALER);
                socket.setsockopt(ZMQ_RCVTIMEO, 3000); // Timeout of 3 seconds
                std::string endpoint = "tcp://localhost:" + port;

                socket.connect(endpoint);
                std::cout << "Connected to " << endpoint << std::endl;

                s_sendmore (socket, std::string("GET_REPLICATION"));
                s_sendmore(socket, std::string(""));
                s_send(socket, cartId);

                std::string reply = s_recv(socket);

                ShoppingCart otherCart = Utils::parseCart(reply);
                if (otherCart.getId() != "nonexistent") {
                    std::lock_guard lock(cartLock); // Lock the cart while merging
                    if (cart.getId() == "nonexistent") {
                        cart = otherCart;
                    } else {
                        cart.merge(otherCart.getItems());
                    }
                }
                socket.close();
            } catch (const zmq::error_t& e) {
                std::cerr << "Error connecting to port " << port << ": " << e.what() << std::endl;
            }
        }); // Thread to replicate the cart to another node
    }
    for (auto& t : threads) {
        if (t.joinable()) { // Check if the thread is joinable before joining, to prevent undefined behavior
            t.join();
        }
    }
    databaseHandler.save(cart); // Other replica can have a newer version of the cart, so save it to the current node too
    if (cart.getId() == "nonexistent") {
        sendErrorMessage("Cart " + cart.getId() + " not found", clientAddr, worker);
    }
    else{
        s_sendmore(*worker, clientAddr);  // Client identity
        s_sendmore(*worker, std::string(""));       // Empty frame
        s_send(*worker, cart.toString()); // The cart
    }
}

void Node::sendErrorMessage(const std::string &message, const std::string &clientAddr, const std::unique_ptr<zmq::socket_t> &worker) {
    if (!clientAddr.empty()) {
        s_sendmore(*worker, clientAddr);  // Client identity
        s_sendmore(*worker, std::string(""));       // Empty frame
    }
    s_send(*worker, message);
}
