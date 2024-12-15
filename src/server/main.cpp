#include <databaseHandler.h>

#include "node.h"
#include "../utils/databaseHandler.h"
#include "../utils/utils.h"
#include <thread>

#define NODE_NUM 7


using namespace std;

int main(int argc, char* argv[]) {
    // Start worker nodes
    std::vector<std::thread> workerThreads;
    std::vector <Node*> nodeList;
    int nodeNum = NODE_NUM; // default case
    if (argc > 1) {
        nodeNum = atoi(argv[1]);
    }
    cout << "Node number: " << nodeNum << endl;
    for (int i = 0; i < nodeNum; i++) {
        sleep(0.5);
        workerThreads.emplace_back([]() {
            Node* node = new Node(rand() % 1000000000);
            node->start();
        });
    }
    sleep(5);
    while (true) {
        std::string command;
        std::cout << "Enter 'add' to add new(s) worker(s)" << std::endl;
        std::cin >> command;
        if (command == "add") {
            std::cout << "Enter the number of workers to add: ";
            int numWorkers;
            std::cin >> numWorkers;
            for (int i = 0; i < numWorkers; i++) {
                sleep(0.5);
                workerThreads.emplace_back([]() {
                    Node* node = new Node(rand() % 1000000000);
                    node->start();
                });
            }
        }
    }

    for (auto& thread : workerThreads) {
        thread.join();
    }

    return 0;
}