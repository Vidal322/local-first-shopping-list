#ifndef PARSER
#define PARSER

#include <regex>
#include <string>
#include <iostream>
#include <sstream>
#include <unordered_set>
#include "../shopping_cart/shoppingCart.cpp"

class Parser{

private:


public:
    Parser()= default;

    static std::vector<std::string> split(const std::string &str, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string token;

        while (std::getline(ss, token, delimiter)) {
            tokens.push_back(token);
        }

        return tokens;
    }

    static std::chrono::time_point<std::chrono::system_clock> string_to_time_point(const std::string& str) {
        long long nanoseconds = std::stoll(str);
        return std::chrono::time_point<std::chrono::system_clock>(std::chrono::nanoseconds(nanoseconds));
    }

    static ShoppingCart parseCart(const std::string& cart){
        std::string id;
        AddWinSet<Item*> items;

        // Extract ShoppingCart ID
        auto idStart = cart.find("Id:");
        auto idEnd = cart.find('\n', idStart);
        id = cart.substr(idStart + 3, idEnd - idStart - 3);

        //std::cout << id << std::endl;

        // Extract elements
        auto elementsStart = cart.find("Elements:");
        auto elementsEnd = cart.find('}');
        std::string elements = cart.substr(elementsStart + 9, elementsEnd - elementsStart - 9);

        for (auto element : split(elements, '\n')){
            auto elementStart = element.find("Element(");
            auto elementEnd = element.find(')');

            if (elementStart == std::string::npos || elementEnd == std::string::npos) {
                //std::cout << "Skipping line: " << element << std::endl;
                continue;
            }

            element = element.substr( elementStart + 8, elementEnd - elementStart - 8);

            auto elementParts = split(element, ',');
            const std::string& elementId = elementParts[0];
            std::string elementValue = elementParts[1].substr(1);
            std::string elementTimestamp = elementParts[2].substr(1);

            Item* item = new Item(elementValue);

            //std::cout << item->toString() << std::endl;

            Element<Item*> elem(std::move(item), string_to_time_point(elementTimestamp), elementId);

            items.addElement(std::move(elem));
        }

        // Extract removed elements
        auto removeElementsStart = cart.find("RemovedIds:");
        auto removeElementsEnd = cart.find('}', removeElementsStart);
        std::string removeElements = cart.substr(removeElementsStart + 11, removeElementsEnd - removeElementsStart - 11);

        for (auto removedElement : split(removeElements, '\n')){
            auto removedElementStart = removedElement.find("#");

            if (removedElementStart == std::string::npos) {
                //std::cout << "Skipping line: " << removedElement << std::endl;
                continue;
            }

            items.addRemovedElement(removedElement.substr(1));
        }

        //std::cout << items.toString() << std::endl;

        return {id, items};
    }

};

#endif