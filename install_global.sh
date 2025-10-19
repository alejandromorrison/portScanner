#!/bin/bash

echo "========================================"
echo "PortWatchCLI Global Installation"
echo "========================================"
echo ""

# Check if running as root
if [ "$EUID" -ne 0 ]; then
    echo "ERROR: This script requires root privileges."
    echo "Please run with sudo to install globally."
    echo ""
    echo "Alternative: Add the build directory to your PATH manually."
    exit 1
fi

# Build the project first
echo "Building PortWatchCLI..."
./build.sh
if [ $? -ne 0 ]; then
    echo "Build failed. Cannot install."
    exit 1
fi

# Create global installation directory
INSTALL_DIR="/usr/local/bin"
echo "Installing to: $INSTALL_DIR"

# Copy executable
echo "Installing executable..."
cp "build/portwatchcli" "$INSTALL_DIR/portwatchcli"
chmod +x "$INSTALL_DIR/portwatchcli"

echo ""
echo "========================================"
echo "Installation completed successfully!"
echo "========================================"
echo ""
echo "PortWatchCLI is now installed globally."
echo "You can now run 'portwatchcli' from anywhere."
echo ""
echo "Test it with:"
echo "  portwatchcli --help"
echo "  portwatchcli --dangerous-only"
echo ""

