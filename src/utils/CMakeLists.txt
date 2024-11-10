# src/utils/CMakeLists.txt

# Add library for utils logic (e.g., databaseHandler)
add_library(utils
    databaseHandler.cpp
)

# Include directories for utils header files
target_include_directories(utils PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
    