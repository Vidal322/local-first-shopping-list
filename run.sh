#!/bin/bash

# Set variables for directories and binary locations
BUILD_DIR="build"
BIN_DIR="$BUILD_DIR/bin"
PROXY_BINARY="$BIN_DIR/proxy_server"
SERVER_BINARY="$BIN_DIR/server_node"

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

# Function to run the proxy
run_proxy() {
    if [ ! -f "$PROXY_BINARY" ]; then
        echo "Proxy binary not found. Building project first..."
        build_project
    fi
    echo "Running proxy server..."
    "$PROXY_BINARY"
}

# Function to run the server
run_server() {
    if [ ! -f "$SERVER_BINARY" ]; then
        echo "Server binary not found. Building project first..."
        build_project
    fi
    echo "Running server node..."
    "$SERVER_BINARY"
}

# Display the menu
echo "Choose an option:"
echo "1) Build the project"
echo "2) Run the proxy server"
echo "3) Run the server node"
echo "4) Exit"

# Read the user choice
read -rp "Enter your choice: " choice

case $choice in
    1)
        build_project
        ;;
    2)
        run_proxy
        ;;
    3)
        run_server
        ;;
    4)
        echo "Exiting."
        ;;
    *)
        echo "Invalid choice. Exiting."
        ;;
esac
