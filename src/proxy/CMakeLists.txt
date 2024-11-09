# CMakeLists.txt in proxy/
# Use pkg-config to find ZeroMQ
pkg_check_modules(ZeroMQ REQUIRED libzmq)

# Define the proxy executable
add_executable(proxy_server main.cpp api.cpp)

# Link ZeroMQ with the proxy target
target_include_directories(proxy_server PRIVATE ${ZeroMQ_INCLUDE_DIRS})
target_link_libraries(proxy_server PRIVATE ${ZeroMQ_LIBRARIES})

# Add include directories for the proxy components
target_include_directories(proxy_server PRIVATE ${CMAKE_SOURCE_DIR}/include)
target_include_directories(proxy_server PRIVATE ${CMAKE_SOURCE_DIR}/src/crdt)
target_include_directories(proxy_server PRIVATE ${CMAKE_SOURCE_DIR}/src/shopping_cart)



