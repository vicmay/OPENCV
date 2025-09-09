# TCL OpenCV Bindings

This project provides TCL bindings to the OpenCV (Open Source Computer Vision) library, allowing you to use OpenCV functionality directly from TCL scripts.

## Features

- Core OpenCV functionality (Mat, basic operations, filters)
- Image processing operations
- Video capture and processing
- Drawing functions
- Feature detection and matching
- Machine learning integration
- **GAPI (Graph API) support** for high-performance image processing pipelines
- **Complete contrib modules** including aruco, face, text, tracking, and more
- CamelCase commands for all multiword operations

## Requirements

- TCL 8.6+
- **Custom OpenCV 4.x build with contrib modules** (required for GAPI and advanced features)
- C++ compiler (GCC/Clang)
- CMake 3.10+
- Git (for downloading source code)

## Installation

### Prerequisites

```bash
# Ubuntu/Debian
sudo apt-get install tcl-dev cmake build-essential git

# CentOS/RHEL
sudo yum install tcl-devel cmake gcc-c++ git

# macOS
brew install tcl-tk cmake git
```

### Building OpenCV with Contrib Modules

This project requires a custom OpenCV build with contrib modules for GAPI and advanced features:

```bash
# Create a directory for OpenCV
mkdir -p ~/opencv-build
cd ~/opencv-build

# Clone OpenCV and contrib modules
git clone https://github.com/opencv/opencv.git
git clone https://github.com/opencv/opencv_contrib.git

# Create build directory
mkdir opencv/build
cd opencv/build

# Configure with contrib modules
cmake -DOPENCV_EXTRA_MODULES_PATH=../../opencv_contrib/modules \
      -DOPENCV_ENABLE_NONFREE=ON \
      -DCMAKE_BUILD_TYPE=Release \
      -DCMAKE_INSTALL_PREFIX=/usr/local \
      ..

# Build (this may take 30-60 minutes)
make -j$(nproc)

# Install (optional)
sudo make install
```

### Building the TCL OpenCV Extension

```bash
# Clone this repository
git clone <repository-url>
cd opencv-tcl

# Build the extension
./build.sh

# Or manually:
mkdir build
cd build
cmake ..
make
sudo make install
```

### Quick Start (Using Build Script)

```bash
# Clone and build everything
git clone <repository-url>
cd opencv-tcl
./build.sh

# Test the extension
echo 'load ./opencv.so; opencv::gapi::info' | tclsh
```

## Usage

### Basic Usage

```tcl
load ./opencv.so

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

### GAPI (Graph API) Usage

```tcl
load ./opencv.so

# Create a GAPI graph
set graph [opencv::gapi::createGraph]

# Add operations to the graph
opencv::gapi::addResize -graph $graph -width 640 -height 480
opencv::gapi::addGaussianBlur -graph $graph -ksizeX 5 -ksizeY 5 -sigmaX 1.0
opencv::gapi::addCanny -graph $graph -threshold1 50 -threshold2 150

# Execute the graph (requires input/output matrices)
# opencv::gapi::run -graph $graph -inputs [list $input_mat] -outputs [list $output_mat]
```

### Contrib Modules Usage

```tcl
load ./opencv.so

# Face detection
set face_cascade [opencv::face::CascadeClassifierCreate]
opencv::face::CascadeClassifierLoad $face_cascade "haarcascade_frontalface_alt.xml"

# Aruco marker detection
set detector [opencv::aruco::ArucoDetectorCreate]
set corners [opencv::aruco::ArucoDetectorDetectMarkers $detector $image]

# SURF feature detection
set surf [opencv::xfeatures2dSURFCreate 400 4 3 0 0]
```

## Available Modules

### Core Modules
- **core** - Matrix operations, math, basic operations
- **imgproc** - Image processing (blur, morphology, etc.)
- **imgcodecs** - Image file I/O (imread, imwrite)
- **highgui** - GUI display (imshow, waitKey, etc.)
- **videoio** - Video/camera I/O (VideoCapture, VideoWriter)
- **drawing** - Drawing functions (line, rectangle, putText, etc.)
- **features2d** - Feature detection/matching (SIFT, ORB, etc.)
- **calib3d** - Camera calibration, 3D, stereo
- **objdetect** - Object detection (Haar, HOG, QR, etc.)
- **ml** - Machine learning (SVM, KNN, etc.)
- **flann** - Nearest neighbor search
- **photo** - Computational photography (denoise, HDR, etc.)
- **stitching** - Image stitching (panorama)
- **dnn** - Deep neural networks
- **gapi** - Graph API for high-performance pipelines

### Contrib Modules
- **xfeatures2d** - Extra 2D features (SURF, etc.)
- **ximgproc** - Extra image processing
- **xphoto** - Extra photo processing
- **face** - Face recognition/analysis
- **text** - Text detection/OCR
- **tracking** - Advanced tracking
- **aruco** - Marker detection
- **bgsegm** - Background segmentation
- **bioinspired** - Bio-inspired vision
- **optflow** - Advanced optical flow
- **saliency** - Visual saliency
- **stereo** - Advanced stereo vision
- **structured_light** - Structured light 3D
- **surface_matching** - 3D surface matching
- **plot** - Plotting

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

### GAPI Functions

- `opencv::gapi::createGraph` - Create a new GAPI graph
- `opencv::gapi::addResize -graph $graph -width W -height H` - Add resize operation
- `opencv::gapi::addGaussianBlur -graph $graph -ksizeX X -ksizeY Y -sigmaX S` - Add blur
- `opencv::gapi::addCanny -graph $graph -threshold1 T1 -threshold2 T2` - Add edge detection
- `opencv::gapi::run -graph $graph -inputs $input_list -outputs $output_list` - Execute graph

### Video

- `opencv::videoCaptureCreate device` - Create video capture
- `opencv::videoCaptureRead cap` - Read frame from capture
- `opencv::videoWriterCreate filename fourcc fps size` - Create video writer

## Troubleshooting

### Common Issues

1. **"undefined symbol: RegisterGapiCommands" error**
   - This occurs when using system OpenCV without GAPI support
   - Solution: Build custom OpenCV with contrib modules as described above

2. **Missing contrib modules**
   - Some modules require opencv_contrib to be built
   - Solution: Ensure OPENCV_EXTRA_MODULES_PATH is set correctly during OpenCV build

3. **Build failures**
   - Check that all dependencies are installed
   - Ensure OpenCV was built successfully before building the TCL extension
   - Verify CMake can find the custom OpenCV installation

### Testing Installation

```bash
# Test basic functionality
echo 'load ./opencv.so; puts "OpenCV TCL loaded successfully"' | tclsh

# Test GAPI module
echo 'load ./opencv.so; set graph [opencv::gapi::createGraph]; puts "GAPI working"' | tclsh

# Test contrib modules
echo 'load ./opencv.so; set surf [opencv::xfeatures2dSURFCreate 400 4 3 0 0]; puts "SURF working"' | tclsh
```

## Project Structure

```
opencv-tcl/
├── src/           # C++ source files
├── include/       # Header files
├── tcl/          # TCL interface files
├── examples/     # Example scripts
├── tests/        # Test scripts
├── docs/         # Documentation
├── build.sh      # Build script
├── CMakeLists.txt
└── README.md
```

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests
5. Submit a pull request

## License

MIT License - see LICENSE file for details. 