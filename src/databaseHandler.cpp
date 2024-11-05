#ifndef DATABASEHANDLER
#define DATABASEHANDLER

#include <string>
#include "shoppingCart.cpp"
#include <fstream>

class DatabaseHandler{
    static void saveLocally(ShoppingCart cart){
        std::string filename = "shoppingCart_" + cart.getId() + ".txt";
        std::ofstream file(filename);

        if(!file.is_open()){
            std::cerr << "Error saving data." << std::endl;
        }
        file << "elements:\n";
        for(auto item: cart.getItems().getElements()){
            file << item.getId() << "," << Element<Item*>::time_point_to_string(item.getTimestamp()) << "," << item.getValue()->toString() << "\n";
        }
        file << "\x1F";
        file << "removedElements:\n";
        for(auto item: cart.getItems().getRemovedElements()){
            file << item.getId() << "," << Element<Item*>::time_point_to_string(item.getTimestamp()) << "," << item.getValue()->toString() << "\n";
        }
    }
}

#endif