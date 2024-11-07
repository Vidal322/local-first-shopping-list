#include "shoppingCart.cpp"
#include "databaseHandler.cpp"
#include <iostream>
#include <thread>
#include "server/server.cpp"

#define NODE_NUM 7


void initServer(){
    Server server(NODE_NUM);
    while(1){ //neste ciclo, a cada x tempo, verifica se todos os nós estão ativos (é preciso ver melhor essa questão no amazon dynamo)

    }
}

int main(int argc, char const *argv[]) {
    if(argc == 2){
        if (argv[0] == "initServer"){
            std::thread();
        }
    }
    ShoppingCart cart;
    Item item1("Item 1");
    Item item2("Item 2");
    Item item3("Item 3");

    cart.addItem(&item1);
    cart.addItem(&item2);
    cart.addItem(&item3);

    cart.printItems();

    cart.removeItem(&item2);
    cart.printItems();

    ShoppingCart cart2;
    Item item4("Item 4");
    Item item5("Item 5");

    cart2.addItem(&item4);
    cart2.addItem(&item5);

    cart.merge(cart2.getItems());

    DatabaseHandler::saveLocally(cart);

    ShoppingCart loadedCart = DatabaseHandler::loadLocally(cart.getId());
    loadedCart.printItems();

    return 0;
}