#include "databaseHandler.h"
#include <filesystem>


void DatabaseHandler::saveLocally(const ShoppingCart& cart) {
    save(cart, "../src/client/database/shoppingCart_");
}

void DatabaseHandler::saveCartonServer(const ShoppingCart &cart, const std::string& nodeId) {
    save(cart, "../src/server/database/" + nodeId + "/shoppingCart_", true);
}

ShoppingCart DatabaseHandler::loadLocally(const std::string& id) {
    return load(id, "../src/client/database/shoppingCart_");
}

ShoppingCart DatabaseHandler::loadfromServer(const std::string &id, const std::string& nodeId) {
    return load(id, "../src/server/database/" + nodeId + "/shoppingCart_");
}

void DatabaseHandler::save(const ShoppingCart &cart, const std::string& directoryURL, bool canCreateDir) {
    std::string filename = directoryURL + cart.getId() + ".txt";
    std::ofstream file(filename);

    if (!file.is_open()) {
        if (canCreateDir) { // folder can not exist, so need to create it first and then create a file there
            std::filesystem::path dirPath = std::filesystem::path(filename).parent_path();

            if (!exists(dirPath)) {
                try {
                    create_directories(dirPath);
                    file.open(filename);
                } catch (const std::filesystem::filesystem_error& e) {
                    std::cerr << "Failed to create directory: " << e.what() << std::endl;
                    return;
                }
            }
            else {
                std::cerr << "Problems creating directory" << std::endl;
                return;
            }
        }
        else {
            std::cerr << "Error saving data." << std::endl;
            return;
        }
    }
    file << "elements:\n";
    for (auto item : cart.getItems().getElements()) {
        file << item.getId() << "," << Element<Item*>::time_point_to_string(item.getTimestamp()) << "," << item.getValue()->toString() << "\n";
    }
    file << "\x1F\n"; // Separator between elements and removed elements
    file << "removedElements:\n";
    for (auto itemID : cart.getItems().getRemovedIds()) {
        file << itemID << "\n";
    }
    file.close();
}

ShoppingCart DatabaseHandler::load(const std::string& idCart, const std::string &directoryURL) {
    std::string filename = directoryURL + idCart + ".txt";
    std::ifstream file(filename);
    //std::cout << "Path: " << std::filesystem::absolute("shoppingCart_") << std::endl;
    if (!file.is_open()) {
        return {"nonexistent", AddWinSet<Item*>()};
    }
    std::string line;
    bool readingElements = true;
    AddWinSet<Item*> items;

    while (std::getline(file, line)) {
        if (line == "\x1F") {
            readingElements = false;
            continue;
        }

        if (readingElements) {
            if (line == "elements:") continue;
            std::istringstream iss(line);
            std::string id, timestamp, value;
            if (std::getline(iss, id, ',') && std::getline(iss, timestamp, ',') && std::getline(iss, value)) {
                //auto item = std::make_unique<Item>(std::move(value)); // Create Item as unique_ptr
                Item* item = new Item(value); // TODO: Ver se é melhor usar rvalue
                Element<Item*> element(std::move(item), Element<Item*>::string_to_time_point(std::move(timestamp)), id); // TODO: Temos rvalue a mais no timestamp
                items.addElement(std::move(element));
            }
        } else {
            if (line == "removedElements:") continue;
            std::istringstream iss(line);
            std::string str;
            if (std::getline(iss, str)) {
                items.addRemovedElement(str);
            }
        }
    }
    return {idCart.data(), items};
}

