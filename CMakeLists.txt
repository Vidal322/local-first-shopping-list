# Main CMakeLists.txt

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

# Include any necessary directories
include_directories(${CMAKE_SOURCE_DIR}/include)
