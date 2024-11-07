#ifndef SERVER
#define SERVER

#include <unordered_set>
#include <random>
#include <algorithm>
#include "node.cpp"

class Server{

public:

    Server(int nodesNum){
        for(int i=0; i<nodesNum; i++){
            nodeList.insert(new Node(generateRandomString(10)));
        }
    }

private:
    std::unordered_set<Node*> nodeList;

    std::string generateRandomString(int length)
    {
        const std::string CHARACTERS
            = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuv"
            "wxyz0123456789";

        std::random_device rd;
        std::mt19937 generator(rd());
        std::uniform_int_distribution<> distribution(
            0, CHARACTERS.size() - 1);

        // Generate the random string
        std::string random_string;
        for (int i = 0; i < length; ++i) {
            random_string
                += CHARACTERS[distribution(generator)];
        }

        return random_string;
    }
};

#endif