# src/crdt/CMakeLists.txt

# Create the CRDT static library
add_library(crdt STATIC crdt.cpp crdtElement.cpp)

# Include directories for the CRDT library
target_include_directories(crdt PUBLIC ${CMAKE_SOURCE_DIR}/include)
