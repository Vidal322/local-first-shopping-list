#ifndef DATABASEHANDLER
#define DATABASEHANDLER

#include <string>
#include "../shopping_cart/shoppingCart.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <mutex>

class DatabaseHandler{
public:
    DatabaseHandler();
    DatabaseHandler(std::string id);
    void save(const ShoppingCart& cart) const;
    ShoppingCart load(const std::string& id) const;
    DatabaseHandler& operator=(DatabaseHandler&& other) noexcept;
    void setUrl(const std::string& url);
private:
    std::string url; // URL of the database
    std::mutex fileMutex; // Mutex to lock the file when writing to it
    std::string buildFileContent(const ShoppingCart& cart) const;
    void writeToFile(const ShoppingCart& cart, const std::string& fileContent) const;
};

#endif