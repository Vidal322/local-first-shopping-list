# src/proxy/CMakeLists.txt

# Add executable for the Proxy Server
add_executable(proxy_server
    main.cpp
    api.cpp
)

# Link necessary libraries (e.g., CRDT, shopping_cart, utils)
target_link_libraries(proxy_server PRIVATE crdt shopping_cart utils)
