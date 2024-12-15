cmake_minimum_required(VERSION 3.22)
project(g11)

set(CMAKE_CXX_STANDARD 17)

# Find OpenSSL and ZeroMQ
find_package(OpenSSL REQUIRED)
set(ZeroMQ_LIBRARY /lib/x86_64-linux-gnu/libzmq.so)

# Add include directories
include_directories(src/crdt src/shopping_cart src/utils src/broker)

# Add shared library for common source files
add_library(common_sources STATIC
        src/shopping_cart/item.cpp
        src/shopping_cart/shoppingCart.cpp
        src/utils/databaseHandler.cpp
        src/utils/utils.cpp
        src/utils/zhelpers.hpp
)

# Add executables for each main program
add_executable(client
        src/client/client.cpp
        src/client/main.cpp
        src/client/menu.cpp
)

add_executable(client2
        src/client/client.cpp
        src/client/main.cpp
        src/client/menu.cpp
)

add_executable(server
        src/server/node.cpp
        src/server/main.cpp
)

add_executable(broker
        src/broker/main.cpp
        src/server/node.cpp
        src/broker/broker.cpp
)

# Link libraries to executables
target_link_libraries(client PRIVATE common_sources ${ZeroMQ_LIBRARY} OpenSSL::Crypto)
target_link_libraries(server PRIVATE common_sources ${ZeroMQ_LIBRARY} OpenSSL::Crypto)
target_link_libraries(broker PRIVATE common_sources ${ZeroMQ_LIBRARY} OpenSSL::Crypto)
target_link_libraries(client2 PRIVATE common_sources ${ZeroMQ_LIBRARY} OpenSSL::Crypto)

# Link ZeroMQ libraries
target_link_libraries(broker PRIVATE ${ZeroMQ_LIBRARY})
target_link_libraries(server PRIVATE ${ZeroMQ_LIBRARY})
target_link_libraries(client PRIVATE ${ZeroMQ_LIBRARY})
target_link_libraries(client2 PRIVATE ${ZeroMQ_LIBRARY})
