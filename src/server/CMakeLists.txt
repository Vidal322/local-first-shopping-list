# src/server/CMakeLists.txt

# Add executable for the Server node
add_executable(server_node
    main.cpp
)

# Link necessary libraries (e.g., CRDT, shopping_cart, utils)
target_link_libraries(server_node PRIVATE crdt shopping_cart utils)
