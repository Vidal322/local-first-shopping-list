# src/shopping_cart/CMakeLists.txt

# Add library for ShoppingCart logic
add_library(shopping_cart
    item.cpp
    shoppingCart.cpp
)

# Include directories for ShoppingCart header files
target_include_directories(shopping_cart PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
