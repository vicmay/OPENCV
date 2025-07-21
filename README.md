# TCL OpenCV Bindings

This project provides TCL bindings to the OpenCV (Open Source Computer Vision) library, allowing you to use OpenCV functionality directly from TCL scripts.

## Features

- Core OpenCV functionality (Mat, basic operations, filters)
- Image processing operations
- Video capture and processing
- Drawing functions
- Feature detection and matching
- Machine learning integration
- CamelCase commands for all multiword operations

## Requirements

- TCL 8.6+
- OpenCV 4.x
- C++ compiler (GCC/Clang)
- CMake 3.10+

## Installation

### Prerequisites

```bash
# Ubuntu/Debian
sudo apt-get install tcl-dev libopencv-dev cmake build-essential

# CentOS/RHEL
sudo yum install tcl-devel opencv-devel cmake gcc-c++

# macOS
brew install tcl-tk opencv cmake
```

### Building

```bash
mkdir build
cd build
cmake ..
make
sudo make install
```

## Usage

```tcl
package require opencv

# Create a matrix
set mat [opencv::matCreate 480 640 CV_8UC3]

# Load an image
set img [opencv::imread "image.jpg"]

# Apply Gaussian blur
set blurred [opencv::gaussianBlur $img 15 15]

# Display image
opencv::imshow "Blurred Image" $blurred
opencv::waitKey 0
```

## API Reference

### Core Functions

- `opencv::matCreate rows cols type` - Create a new matrix
- `opencv::imread filename` - Load image from file
- `opencv::imwrite filename mat` - Save matrix to file
- `opencv::imshow window_name mat` - Display matrix in window
- `opencv::waitKey delay` - Wait for key press

### Image Processing

- `opencv::gaussianBlur src ksize_x ksize_y` - Apply Gaussian blur
- `opencv::cvtColor src code` - Convert color space
- `opencv::threshold src thresh maxval type` - Apply threshold
- `opencv::canny src threshold1 threshold2` - Edge detection

### Video

- `opencv::videoCaptureCreate device` - Create video capture
- `opencv::videoCaptureRead cap` - Read frame from capture
- `opencv::videoWriterCreate filename fourcc fps size` - Create video writer

## Project Structure

```
opencv-tcl/
├── src/           # C++ source files
├── include/       # Header files
├── tcl/          # TCL interface files
├── examples/     # Example scripts
├── tests/        # Test scripts
├── docs/         # Documentation
└── CMakeLists.txt
```

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests
5. Submit a pull request

## License

MIT License - see LICENSE file for details. 