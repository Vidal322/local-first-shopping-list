# Root CMakeLists.txt

# Minimum required version of CMake
cmake_minimum_required(VERSION 3.10)

# Project name
project(ShoppingListProject)

# Enable pkg-config globally
find_package(PkgConfig REQUIRED)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)

# Set the output directories for executables and libraries
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# Add the source subdirectories
add_subdirectory(src)

# Optionally add external dependencies, e.g., ZMQ
# find_package(ZMQ REQUIRED)
# find_package(JSON REQUIRED)


# Include directories for headers 

# Include directories for the client
target_include_directories(client
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/src/crdt
        ${CMAKE_CURRENT_SOURCE_DIR}/src/shopping_cart
        ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)

# Include directories for the proxy server
target_include_directories(proxy_server
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/src/crdt
        ${CMAKE_CURRENT_SOURCE_DIR}/src/shopping_cart
        ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)

# Include directories for the server
target_include_directories(server
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/src/crdt
        ${CMAKE_CURRENT_SOURCE_DIR}/src/shopping_cart
        ${CMAKE_CURRENT_SOURCE_DIR}/src/utils
)