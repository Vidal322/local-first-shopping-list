#include "client.h"

Client::Client() {
    clientId = Utils::generateUniqueId();
    databaseHandler = DatabaseHandler("../src/client/database/" + clientId + "/shoppingCart_");
}

Client::Client(std::string id) {
    clientId = std::move(id);
    databaseHandler = DatabaseHandler("../src/client/database/" + clientId + "/shoppingCart_");
}

std::unique_ptr<zmq::socket_t> Client::connect(zmq::context_t & context) {
    std::cout << "I: connecting to server..." << std::endl;
    auto client = std::make_unique<zmq::socket_t>(context, ZMQ_REQ);
    client->connect ("tcp://localhost:5559");

    //  Configure socket to not wait at close time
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
                    currentCart = Utils::parseCart(reply);
                    std::cout << "Received Cart ID: " << currentCart.getId() << std::endl;
                    saveCurrentCartToLocal();
                    retries_left = 0; // can close the socket, since we received the correct Response
                    break;
                }
                std::cout << "Retrying: Reply does not match a cart, retrying" << std::endl;
            }
            else if (--retries_left == 0) {
                std::cout << "Error: Server seems to be offline, abandoning." << std::endl;
                break;
            }
            else {
                std::cout << "Retrying: No response from server, retrying" << std::endl;
                //  Old socket will be confused; close it and open a new one
                client = connect(context); //It is a unique pointer, so no need to delete it
                break;
            }
        }
    }
}

void Client::put() {
    zmq::context_t context(1);
    auto client = connect(context);
    std::string operation = "PUT";
    int retries_left = REQUEST_RETRIES;
    while (retries_left > 0) {
        s_sendmore(*client, operation);
        s_sendmore(*client, std::string(""));
        s_send(*client, currentCart.toString());
        bool expectReply = true;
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
                std::cout << "Retrying: Reply does not match a cart, retrying" << std::endl;
            }
            else if (--retries_left == 0) {
                std::cout << "Error: Server seems to be offline, abandoning." << std::endl;
                break;
            }
            else {
                std::cout << "Retrying: No response from server, retrying" << std::endl;
                //  Old socket will be confused; close it and open a new one
                client = connect(context); //It is a unique pointer, so no need to delete it
                break;
            }
        }
    }
}

void Client::saveCurrentCartToLocal() {
    databaseHandler.save(currentCart, clientId);
}

void Client::loadCartFromLocal(const std::string& cartID) {
    currentCart = DatabaseHandler::loadLocally(cartID, clientId);
}

void Client::addItem(Item *item) {
    currentCart.addItem(std::move(item));
}

void Client::removeItem(Item *item) {
    currentCart.removeItem(std::move(item));
}

void Client::setCurrentCart(const ShoppingCart &cart) {
    currentCart = cart;
}

std::string Client::getId() {
    return clientId;
}

