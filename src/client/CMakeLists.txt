# src/client/CMakeLists.txt

# Add executable for the Client
add_executable(client
    main.cpp
)

# Link necessary libraries (e.g., CRDT, shopping_cart, utils)
target_link_libraries(client PRIVATE crdt shopping_cart utils)
