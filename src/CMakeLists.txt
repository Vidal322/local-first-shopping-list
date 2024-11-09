# src/CMakeLists.txt

# Add the subdirectories for each module
add_subdirectory(proxy)
add_subdirectory(crdt)
add_subdirectory(shopping_cart)
add_subdirectory(server)

# Optionally add external dependencies
# find_package(ZMQ REQUIRED)
# find_package(JSON REQUIRED)



# Add any additional include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

