#include "databaseHandler.h"
#include <filesystem>

DatabaseHandler::DatabaseHandler(std::string url) {
    this->url = std::move(url);
}
void DatabaseHandler::save(const ShoppingCart &cart) const{
    std::string fileContent = buildFileContent(cart);

    { //TODO use locks in here, so that the file is not written by multiple threads at the same time (when everything is done)
        writeToFile(cart, fileContent);
    }
}

void DatabaseHandler::setUrl(const std::string &url) {
    this->url = url;
}

std::string DatabaseHandler::buildFileContent(const ShoppingCart &cart) const{
    std::ostringstream fileContent;
    fileContent << "elements:\n";
    for (auto item : cart.getItems().getElements()) {
        fileContent << item.getId() << ","
                    << Element<Item*>::time_point_to_string(item.getTimestamp()) << ","
                    << item.getValue()->toString() << "\n";
    }

    fileContent << "\x1F\n"; // Separator between elements and removed elements

    fileContent << "removedElements:\n";
    for (auto itemID : cart.getItems().getRemovedIds()) {
        fileContent << itemID << "\n";
    }

    return fileContent.str();
}

void DatabaseHandler::writeToFile(const ShoppingCart &cart, const std::string &fileContent) const {
    //std::lock_guard lock(fileMutex);
    std::string filename = url + cart.getId() + ".txt";
    std::ofstream file(filename);

    if (!file.is_open()) {
        std::filesystem::path dirPath = std::filesystem::path(filename).parent_path();
        if (!exists(dirPath)) {
            try {
                create_directories(dirPath);
                file.open(filename);
            } catch (const std::filesystem::filesystem_error &e) {
                std::cerr << "Failed to create directory: " << e.what() << std::endl;
                return;
            }
        } else {
            std::cerr << "Problems creating directory" << std::endl;
            return;
        }
    }
    file << fileContent;
    file.close();
}

ShoppingCart DatabaseHandler::load(const std::string& idCart) const{
    std::string filename = url + idCart + ".txt";
    std::ifstream file;
    { //TODO use locks in here, so that the file is not read by multiple threads at the same time (when everything is done)
        //std::lock_guard lock(fileMutex);
        file.open(filename);
    }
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
                Item* item = new Item(value);
                Element element(std::move(item), Element<Item*>::string_to_time_point(std::move(timestamp)), id);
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


DatabaseHandler& DatabaseHandler::operator=(DatabaseHandler&& other) noexcept{
    if (this != &other) {
        this->url = std::move(other.url);
    }
    return *this;
}
