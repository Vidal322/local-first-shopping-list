#include "utils.h"

#include <openssl/sha.h>


std::vector<std::string> Utils::split(const std::string &str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;

    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }

    return tokens;
}


std::chrono::time_point<std::chrono::system_clock> Utils::string_to_time_point(const std::string& str) {
    long long nanoseconds = std::stoll(str);
    return std::chrono::time_point<std::chrono::system_clock>(std::chrono::nanoseconds(nanoseconds));
}


ShoppingCart Utils::parseCart(const std::string& cart) {
    std::string id;
    AddWinSet<Item*> items;

    // Extrair ID do carrinho
    auto idStart = cart.find("Id:");
    auto idEnd = cart.find('\n', idStart);
    id = cart.substr(idStart + 3, idEnd - idStart - 4);
    id.erase(std::remove(id.begin(), id.end(), ' '), id.end()); // Remove espaços em branco

    // Extrair elementos
    auto elementsStart = cart.find("Elements:");
    auto elementsEnd = cart.find('}');
    std::string elements = cart.substr(elementsStart + 9, elementsEnd - elementsStart - 9);

    for (auto element : split(elements, '\n')) {
        auto elementStart = element.find("Element(");
        auto elementEnd = element.find(')');

        if (elementStart == std::string::npos || elementEnd == std::string::npos) {
            continue;
        }

        element = element.substr(elementStart + 8, elementEnd - elementStart - 8);

        auto elementParts = split(element, ',');
        const std::string& elementId = elementParts[0];
        std::string elementValue = elementParts[1].substr(1);
        std::string elementTimestamp = elementParts[2].substr(1);

        Item* item = new Item(elementValue);

        Element<Item*> elem(std::move(item), string_to_time_point(elementTimestamp), elementId);
        items.addElement(std::move(elem));
    }

    auto removeElementsStart = cart.find("RemovedIds:");
    auto removeElementsEnd = cart.find('}', removeElementsStart);
    std::string removeElements = cart.substr(removeElementsStart + 11, removeElementsEnd - removeElementsStart - 11);

    for (auto removedElement : split(removeElements, '\n')) {
        auto removedElementStart = removedElement.find("#");

        if (removedElementStart == std::string::npos) {
            continue;
        }

        items.addRemovedElement(removedElement.substr(1));
    }

    return ShoppingCart(std::move(id), items);
}

std::string Utils::sha256(const std::string str)
{
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, str.c_str(), str.size());
    SHA256_Final(hash, &sha256);
    std::stringstream ss;
    for(int i = 0; i < SHA256_DIGEST_LENGTH; i++)
    {
        ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
    }
    return ss.str();
}

unsigned long long Utils::hex_str_to_bin_str(const std::string hex) {
    if (hex.length() < 16) {
        throw std::invalid_argument("Hex string is too short to represent 64 bits");
    }

    std::string truncated_hex = hex.substr(0, 16);
    unsigned long long result = 0;
    std::stringstream ss(truncated_hex);
    ss >> std::hex >> result;

    return result;
}

// Helper function to generate a unique ID, with SHA256
std::string Utils::generateUniqueId() {
    const auto now = std::chrono::system_clock::now();
    const auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count();

    std::random_device rd;
    std::mt19937 generator(rd());
    std::uniform_int_distribution<int> distribution(0, 99999);
    const int random_value = distribution(generator);

    std::stringstream ss;
    ss << now_ms << "_" << random_value;
    return sha256(ss.str());
}

void Utils::receiveEmptyFrame(zmq::socket_t& socket) {
    std::string empty = s_recv(socket);
    assert(empty.size() == 0);
}