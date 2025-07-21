#!/bin/bash

# Build script for TCL OpenCV bindings

set -e

echo "Building TCL OpenCV bindings..."

# Check if we're in the right directory
if [ ! -f "CMakeLists.txt" ]; then
    echo "Error: CMakeLists.txt not found. Please run this script from the project root."
    exit 1
fi

# Create build directory
mkdir -p build
cd build

# Configure with CMake
echo "Configuring with CMake..."
cmake ..

# Build
echo "Building..."
make -j$(nproc)

echo "Build completed successfully!"
echo ""
echo "To install:"
echo "  sudo make install"
echo ""
echo "To run tests:"
echo "  make test"
echo ""
echo "To run examples:"
echo "  cd examples"
echo "  tclsh basic_image_processing.tcl <image_file>"
echo "  tclsh video_capture.tcl <camera_device_or_video_file>"
echo "  tclsh drawing_demo.tcl" 