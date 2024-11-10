# src/crdt/CMakeLists.txt

# Add library for CRDT logic
add_library(crdt INTERFACE)

# Include directories for CRDT header files
target_include_directories(crdt INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})