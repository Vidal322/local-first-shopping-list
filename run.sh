#!/bin/bash

# Set variables for directories and binary locations
BUILD_DIR="build"
BIN_DIR="$BUILD_DIR/bin"

# List of possible binaries (add all targets here)
BINARY_LIST=(
    "proxy_server"
    "server_node"
)

# Function to build the project
build_project() {
    echo "Building the project..."
    # Create the build directory if it doesn't exist
    mkdir -p "$BUILD_DIR"
    cd "$BUILD_DIR" || exit
    cmake ..
    cmake --build .
    cd ..
    echo "Build completed. Binaries are in $BIN_DIR."
}

# Function to run a target binary
run_target() {
    local target_name=$1
    local target_binary="$BIN_DIR/$target_name"

    if [ ! -f "$target_binary" ]; then
        echo "$target_name binary not found. Building project first..."
        build_project
    fi
    echo "Running $target_name..."
    "$target_binary"
}

# Display the menu dynamically based on available binaries
echo "Choose an option:"
echo "0) Build the project"
for i in "${!BINARY_LIST[@]}"; do
    echo "$((i+1))) Run ${BINARY_LIST[$i]}"
done
echo "$(( ${#BINARY_LIST[@]} + 1 )) ) Exit"

# Read the user choice
read -rp "Enter your choice: " choice

# Handle the user's choice
if [ "$choice" -eq 0 ]; then
    build_project
elif [ "$choice" -ge 1 ] && [ "$choice" -le "${#BINARY_LIST[@]}" ]; then
    run_target "${BINARY_LIST[$((choice-1))]}"
else
    echo "Invalid choice. Exiting."
fi
