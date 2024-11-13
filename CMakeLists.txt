cmake_minimum_required(VERSION 3.22)
project(g11)

set(CMAKE_CXX_STANDARD 14)

# Add main include directories
include_directories(src/crdt src/shopping_cart src/utils)

# Add shared library for common source files
add_library(common_sources STATIC
        src/shopping_cart/item.cpp
        src/shopping_cart/shoppingCart.cpp
        src/utils/databaseHandler.cpp
        src/utils/parser.cpp
)

# Add executables for each main program
add_executable(client
        src/client/client.cpp
        src/client/main.cpp
        src/utils/zhelpers.hpp
)

add_executable(proxy
        src/proxy/api.cpp
        src/proxy/main.cpp
)

add_executable(server
        src/server/node.cpp
        src/server/main.cpp
        src/utils/zhelpers.hpp
)

add_executable(broker
        src/broker/main.cpp
        src/broker/req_repBroker.cpp
        src/utils/zhelpers.hpp
)

# Link the common library to all executables
target_link_libraries(client PRIVATE common_sources ${ZeroMQ_LIBRARY})
target_link_libraries(proxy PRIVATE common_sources)
target_link_libraries(server PRIVATE common_sources ${ZeroMQ_LIBRARY})
target_link_libraries(broker PRIVATE common_sources ${ZeroMQ_LIBRARY})

# Include directories for each executable
target_include_directories(client PRIVATE src/crdt src/shopping_cart src/utils)
target_include_directories(proxy PRIVATE src/crdt src/shopping_cart src/utils)
target_include_directories(server PRIVATE src/crdt src/shopping_cart src/utils)


set(ZeroMQ_LIBRARY /lib/x86_64-linux-gnu/libzmq.so)
set(CZMQ_LIBRARY /lib/x86_64-linux-gnu/libczmq.so)
target_link_libraries(proxy PRIVATE ${ZeroMQ_LIBRARY})
target_link_libraries(broker PRIVATE ${ZeroMQ_LIBRARY} ${CZMQ_LIBRARY})
target_link_libraries(server PRIVATE ${ZeroMQ_LIBRARY})
target_link_libraries(client PRIVATE ${ZeroMQ_LIBRARY})
