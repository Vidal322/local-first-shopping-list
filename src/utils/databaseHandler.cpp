#include "databaseHandler.h"


void DatabaseHandler::saveLocally(ShoppingCart cart) {
    std::string filename = "../client/database/shoppingCart_" + cart.getId() + ".txt";
    std::ofstream file(filename);
    std::cout << filename << std::endl;

    if (!file.is_open()) {
        std::cerr << "Error saving data." << std::endl;
        return;
    }
    file << "elements:\n";
    for (auto item : cart.getItems().getElements()) {
        file << item.getId() << "," << Element<Item*>::time_point_to_string(item.getTimestamp()) << "," << item.getValue()->toString() << "\n";
    }
    file << "\x1F"; // Separator between elements and removed elements
    file << "removedElements:\n";
    for (auto itemID : cart.getItems().getRemovedIds()) {
        file << itemID << "\n";
    }
}

ShoppingCart DatabaseHandler::loadLocally(std::string id) {
    std::string filename = "../client/database/shoppingCart_" + id + ".txt";
    std::ifstream file(filename);
    if (!file.is_open()) {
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
                //auto item = std::make_unique<Item>(std::move(value)); // Create Item as unique_ptr
                Item* item = new Item(value); // TODO: Ver se é melhor usar rvalue
                Element<Item*> element(std::move(item), Element<Item*>::string_to_time_point(std::move(timestamp)), id); // TODO: Temos rvalue a mais no timestamp
                items.addElement(std::move(element));
            }
        } else {
            if (line == "removedElements:") continue;
            std::istringstream iss(line);
            std::string id, timestamp, value;
            if (std::getline(iss, id, ',') && std::getline(iss, timestamp, ',') && std::getline(iss, value)) {
                //auto item = std::make_unique<Item>(std::move(value)); // TODO: ver unique_ptr -> eficiencia
                Item* item = new Item(value); // TODO: Ver se é melhor usar rvalue
                Element<Item*> element(std::move(item), Element<Item*>::string_to_time_point(std::move(timestamp)), id);// TODO: Temos rvalue a mais no timestamp
                items.addRemovedElement(std::move(element));
            }
        }
    }
    return ShoppingCart(id, items);
}
