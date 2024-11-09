# src/shopping_cart/CMakeLists.txt

# Create the shopping cart static library
add_library(shopping_cart STATIC shoppingCart.cpp item.cpp)

# Include directories for the shopping cart library
#target_include_directories(shopping_cart PUBLIC ${CMAKE_SOURCE_DIR}/include)
target_include_directories(shopping_cart PUBLIC ${CMAKE_SOURCE_DIR}/src/crdt)
