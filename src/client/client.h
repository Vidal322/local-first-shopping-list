#ifndef G11_CLIENT_H
#define G11_CLIENT_H

#include <databaseHandler.h>
#include <iostream>
#include "shoppingCart.h"
#include "../utils/zhelpers.hpp"
#include "../utils/utils.h"
#include <utility>

#define REQUEST_RETRIES 4
#define REQUEST_TIMEOUT 3500

class Client {
public:
    Client();
    explicit Client(std::string id);
    void loadCartFromLocal(const std::string& id);
    void addItem(Item* item);
    void removeItem(Item* item);
    void saveCurrentCartToLocal() const;
    void get(const std::string& message);
    void put() const;
    void setCurrentCart(const ShoppingCart& cart);
    void syncCartWithServer();
    std::string getId();
    ShoppingCart getCurrentCart();
    void setID(const std::string& id);
private:
    std::string clientId;
    ShoppingCart currentCart;
    DatabaseHandler databaseHandler;
    static std::unique_ptr<zmq::socket_t> connect(zmq::context_t& context);
};

#endif // G11_CLIENT_H