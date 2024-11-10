# src/CMakeLists.txt

# Add the subdirectories for each module
add_subdirectory(crdt)
add_subdirectory(shopping_cart)
add_subdirectory(utils)
add_subdirectory(client)
add_subdirectory(proxy)
add_subdirectory(server)

# Optionally add external dependencies
# find_package(ZMQ REQUIRED)
# find_package(JSON REQUIRED)

# Link the utils library to other targets
target_link_libraries(proxy_server PRIVATE utils)
target_link_libraries(client PRIVATE utils)

# Add explicit include directories for each module
target_include_directories(crdt PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/crdt)
target_include_directories(shopping_cart PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/shopping_cart)
target_include_directories(utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/utils)
