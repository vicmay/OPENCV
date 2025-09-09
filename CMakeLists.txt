cmake_minimum_required(VERSION 3.10)
project(opencv-tcl VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find required packages
find_package(TCL REQUIRED)
find_package(PkgConfig REQUIRED)

# Use custom OpenCV build instead of system package
set(OpenCV_DIR "/home/user/OPENCV-GIT/opencv/build")
find_package(OpenCV REQUIRED PATHS "/home/user/OPENCV-GIT/opencv/build" NO_DEFAULT_PATH)

# Include directories
include_directories(${TCL_INCLUDE_PATH})
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${OpenCV_INCLUDE_DIRS}/opencv2/gapi/include)
include_directories(include)

# Source files
set(SOURCES
    src/opencv_tcl.cpp
    src/mat_wrapper.cpp
    src/image_processing.cpp
    src/video_capture.cpp
    src/drawing.cpp
    src/feature_detection.cpp
    src/utils.cpp
    src/ml.cpp
    src/core.cpp
    src/imgproc.cpp
    src/imgcodecs.cpp
    src/highgui.cpp
    src/videoio.cpp
    src/handles.cpp
    src/calib3d.cpp
    src/objdetect.cpp
    src/flann.cpp
    src/photo.cpp
    src/stitching.cpp
    src/dnn.cpp
    src/ximgproc.cpp
    src/xphoto.cpp
    src/xfeatures2d.cpp
    src/face.cpp
    src/text.cpp
    src/tracking.cpp
    src/aruco.cpp
    src/bgsegm.cpp
    src/bioinspired.cpp
    src/optflow.cpp
    src/saliency.cpp
    src/stereo.cpp
    src/structured_light.cpp
    src/surface_matching.cpp
    src/plot.cpp
    src/gapi.cpp
)

# Create shared library
add_library(opencv_tcl SHARED ${SOURCES})

# Link libraries
target_link_libraries(opencv_tcl ${TCL_LIBRARY} ${OpenCV_LIBS} opencv_gapi)

# Set output name
set_target_properties(opencv_tcl PROPERTIES
    OUTPUT_NAME "opencv"
    PREFIX ""
)

# Installation
install(TARGETS opencv_tcl
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

# Install TCL package files
install(DIRECTORY tcl/
    DESTINATION lib/opencv
    FILES_MATCHING PATTERN "*.tcl"
)

# Install examples
install(DIRECTORY examples/
    DESTINATION share/opencv-tcl/examples
    FILES_MATCHING PATTERN "*.tcl"
)

# Install documentation
install(DIRECTORY docs/
    DESTINATION share/opencv-tcl/docs
    FILES_MATCHING PATTERN "*.md"
)

# Create pkgIndex.tcl
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/tcl/pkgIndex.tcl.in
    ${CMAKE_CURRENT_BINARY_DIR}/pkgIndex.tcl
    @ONLY
)

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/pkgIndex.tcl
    DESTINATION lib/opencv
)

# Testing
enable_testing()
add_subdirectory(tests)

# Print configuration info
message(STATUS "TCL version: ${TCL_VERSION}")
message(STATUS "OpenCV version: ${OpenCV_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}") 