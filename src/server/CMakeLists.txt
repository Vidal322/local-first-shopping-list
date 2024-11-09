# src/server/CMakeLists.txt

# Define the executable for the server node
add_executable(server_node main.cpp)

# Link necessary libraries (for example, linking ZMQ if used)
# target_link_libraries(server_node zmq)

# Add include directories for the server node components
target_include_directories(server_node PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(server_node PRIVATE ${CMAKE_SOURCE_DIR}/src/crdt)
target_include_directories(server_node PRIVATE ${CMAKE_SOURCE_DIR}/src/shopping_cart)