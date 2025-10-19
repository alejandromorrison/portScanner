#!/bin/bash

echo "========================================"
echo "PortWatchCLI Build Script"
echo "========================================"
echo ""

# Check if build directory exists
if [ -d "build" ]; then
    echo "Build directory exists. Cleaning..."
    rm -rf build
fi

# Create build directory
echo "Creating build directory..."
mkdir build
cd build

echo ""
echo "Running CMake configuration..."
cmake ..

if [ $? -ne 0 ]; then
    echo ""
    echo "ERROR: CMake configuration failed!"
    echo "Please ensure CMake is installed."
    exit 1
fi

echo ""
echo "Building project..."
make

if [ $? -ne 0 ]; then
    echo ""
    echo "ERROR: Build failed!"
    exit 1
fi

echo ""
echo "========================================"
echo "Build completed successfully!"
echo "========================================"
echo ""
echo "Executable location: build/portwatchcli"
echo ""
echo "To run the program:"
echo "  ./build/portwatchcli --help"
echo ""
echo "Or install system-wide:"
echo "  sudo make install"
echo ""

