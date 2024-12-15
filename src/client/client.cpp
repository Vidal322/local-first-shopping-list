#include "client.h"
#include <thread>
Client::Client() : clientId(Utils::generateUniqueId()),
      databaseHandler("../src/client/database/" + clientId + "/shoppingCart_") {
    this->currentCart.setId("nonexistent");
    this->syncCartWithServer();
}

Client::Client(std::string id) : clientId(std::move(id)),
    databaseHandler("../src/client/database/" + clientId + "/shoppingCart_") {
    this->currentCart.setId("nonexistent");
    this->syncCartWithServer();

}

void Client::setID(const std::string &id)  {
    clientId = id;
    databaseHandler.setUrl("../src/client/database/" + clientId + "/shoppingCart_");
}

std::unique_ptr<zmq::socket_t> Client::connect(zmq::context_t & context) {
    //std::cout << "I: connecting to server..." << std::endl;
    auto client = std::make_unique<zmq::socket_t>(context, ZMQ_REQ);
    client->connect ("tcp://localhost:5559");

    //  Configure socket to not wait at time
    int linger = 0;
    client->setsockopt (ZMQ_LINGER, &linger, sizeof (linger));
    return client;
}


void Client::get(const std::string& cartID) {
    zmq::context_t context(1);
    auto client = connect(context);
    std::string operation = "GET";
    int retries_left = REQUEST_RETRIES;
    while (retries_left > 0) {
        s_sendmore(*client, operation);
        s_sendmore(*client, std::string(""));
        s_send(*client, cartID);
        bool expectReply = true;
        while (expectReply) {
            //  Poll socket for a reply, with timeout
            zmq::pollitem_t items[] = {
                { *client, 0, ZMQ_POLLIN, 0 } };
            zmq::poll (&items[0], 1, REQUEST_TIMEOUT);

            if (items[0].revents & ZMQ_POLLIN) {
                std::string reply = s_recv(*client);
                if (reply.compare(0, 12, "ShoppingCart") == 0){ //checks if first characters are ShoppingCart (As it is supposed to be, unless an error is sent)
                    ShoppingCart serverCart = Utils::parseCart(reply);
                    currentCart.merge(serverCart.getItems());
                    //std::cout << "Received Cart ID: " << currentCart.getId() << std::endl;
                    saveCurrentCartToLocal();
                    retries_left = 0; // can close the socket, since we received the correct Response
                    break;
                }
                //std::cout << "Retrying: Reply does not match a cart, retrying" << std::endl;
            }
            else if (--retries_left == 0) {
                //std::cout << "Error: Server seems to be offline, abandoning." << std::endl;
                break;
            }
            else {
                //std::cout << "Retrying: No response from server, retrying" << std::endl;
                //  Old socket will be confused; close it and open a new one
                client = connect(context); //It is a unique pointer, so no need to delete it
                break;
            }
        }
    }
}

void Client::put() const
{
    zmq::context_t context(1);
    auto client = connect(context);
    std::string operation = "PUT";
    int retries_left = REQUEST_RETRIES;
    while (retries_left > 0) {
        s_sendmore(*client, operation);
        s_sendmore(*client, std::string(""));
        s_send(*client, currentCart.toString());
        constexpr bool expectReply = true;
        while (expectReply) {
            //  Poll socket for a reply, with timeout
            zmq::pollitem_t items[] = {
                { *client, 0, ZMQ_POLLIN, 0 } };
            zmq::poll (&items[0], 1, REQUEST_TIMEOUT);

            if (items[0].revents & ZMQ_POLLIN) {
                std::string reply = s_recv(*client);
                if (reply.compare(0, 4, "Cart") == 0){ //checks if first characters are Cart (As it is supposed to be, unless an error is sent)
                    std::cout << "Saved Cart ID: " << currentCart.getId() << std::endl;
                    retries_left = 0; // can close the socket, since we received the correct Response
                    break;
                }
                //std::cout << "Retrying: Reply does not match a cart, retrying" << std::endl;
            }
            else if (--retries_left == 0) {
                //std::cout << "Error: Server seems to be offline, abandoning." << std::endl;
                break;
            }
            else {
                //std::cout << "Retrying: No response from server, retrying" << std::endl;
                //  Old socket will be confused; close it and open a new one
                client = connect(context); //It is a unique pointer, so no need to delete it
                break;
            }
        }
    }
}

void Client::saveCurrentCartToLocal() const
{
    databaseHandler.save(currentCart);
}

void Client::loadCartFromLocal(const std::string& cartID) {
    currentCart = databaseHandler.load(cartID);
}

void Client::addItem(Item *item) {
    currentCart.addItem(std::move(item));
    databaseHandler.save(currentCart);
}

void Client::removeItem(Item *item) {
    currentCart.removeItem(item);
    databaseHandler.save(currentCart);
}

void Client::setCurrentCart(const ShoppingCart &cart) {
    currentCart = cart;
}

std::string Client::getId() {
    return clientId;
}

    void Client::syncCartWithServer() {
    std::thread syncThread([this]() {
        while (true) {
            if (currentCart.getId() == "nonexistent")
                std::this_thread::sleep_for(std::chrono::seconds(10));

            //std::cout << "Starting cart synchronization..." << std::endl;

            // Fetch the current cart from the server
            this->get(currentCart.getId());

            // Push the updated cart back to the server
            this->put();

            //std::cout << "Cart synchronization completed. Waiting for the next sync..." << std::endl;

            // Sleep for 30 seconds before the next synchronization
            std::this_thread::sleep_for(std::chrono::seconds(10));
        }
    });

    syncThread.detach(); // Detach the thread to allow it to run independently
}

ShoppingCart Client::getCurrentCart()
{
    return currentCart;
}
