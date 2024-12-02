#include "shoppingCart.h"
#include <string>

int main() {
    ShoppingCart cart;
    Item item1("Item 1");
    Item item2("Item 2");
    Item item3("Item 3");

    cart.printItems();
    
    return 0;
}