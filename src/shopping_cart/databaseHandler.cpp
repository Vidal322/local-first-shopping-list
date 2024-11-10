#ifndef DATABASEHANDLER
#define DATABASEHANDLER

#include <string>
#include "shoppingCart.cpp"
#include <fstream>
#include <sstream>

class DatabaseHandler{

public:
    static void saveLocally(ShoppingCart cart){
        std::string filename = "database/shoppingCart_" + cart.getId() + ".txt";
        std::ofstream file(filename);
        std::cout << filename << std::endl;

        if(!file.is_open()){
            std::cerr << "Error saving data." << std::endl;
            return;
        }
        file << "elements:\n";
        for(auto item: cart.getItems().getElements()){
            file << item.getId() << "," << Element<Item*>::time_point_to_string(item.getTimestamp()) << "," << item.getValue()->toString() << "\n";
        }
        file << "\x1F";
        file << "removedElements:\n";
        for(auto itemID: cart.getItems().getRemovedIds()){
            file << itemID << "\n";
        }
    }

    static ShoppingCart loadLocally(std::string id){
        std::string filename = "database/shoppingCart_" + id + ".txt";
        std::ifstream file(filename);
        if(!file.is_open()){
            throw std::runtime_error("Error loading data.");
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
                    Item* item = new Item(std::move(value)); // Assuming Item has a constructor that takes a string
                    Element<Item*> element(std::move(item), Element<Item*>::string_to_time_point(std::move(timestamp)), id);
                    items.addElement(std::move(element));
                }
            } else {
                if (line == "removedElements:") continue;
                std::istringstream iss(line);
                std::string id, timestamp, value;
                if (std::getline(iss, id, ',') && std::getline(iss, timestamp, ',') && std::getline(iss, value)) {
                    Item* item = new Item(std::move(value)); // Assuming Item has a constructor that takes a string
                    Element<Item*> element(std::move(item), Element<Item*>::string_to_time_point(std::move(timestamp)), id);
                    items.addRemovedElement(std::move(element));
                }
            }
        }
        return ShoppingCart(id, items);
    }
};

#endif