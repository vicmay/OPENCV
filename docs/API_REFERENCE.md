# TCL OpenCV Bindings API Reference

## Overview

The TCL OpenCV bindings provide a comprehensive interface to the OpenCV library, allowing you to perform computer vision tasks directly from TCL scripts. The bindings support both snake_case and camelCase command names for maximum compatibility.

## Installation

```bash
# Build and install
./build.sh
sudo make install

# Load in TCL
package require opencv
```

## Core Functions

### Matrix Operations

#### `mat_create` / `matCreate`
Creates a new matrix with specified dimensions and type.

**Syntax:**
```tcl
mat_create rows cols type ?name?
```

**Parameters:**
- `rows`: Number of rows (height)
- `cols`: Number of columns (width)
- `type`: Matrix type (e.g., `CV_8UC3`, `CV_32FC1`)
- `name`: Optional matrix name (auto-generated if not provided)

**Returns:** Matrix identifier string

**Example:**
```tcl
set mat [opencv::mat_create 480 640 $opencv::CV_8UC3 "my_image"]
```

#### `mat_destroy` / `matDestroy`
Destroys a matrix and frees its memory.

**Syntax:**
```tcl
mat_destroy mat_name
```

**Parameters:**
- `mat_name`: Matrix identifier to destroy

### Image I/O

#### `imread`
Loads an image from file.

**Syntax:**
```tcl
imread filename ?flags?
```

**Parameters:**
- `filename`: Path to image file
- `flags`: Optional read flags (default: `IMREAD_COLOR`)

**Returns:** Matrix identifier

**Example:**
```tcl
set img [opencv::imread "image.jpg"]
```

#### `imwrite`
Saves a matrix as an image file.

**Syntax:**
```tcl
imwrite filename mat
```

**Parameters:**
- `filename`: Output file path
- `mat`: Matrix to save

**Example:**
```tcl
opencv::imwrite "output.jpg" $img
```

#### `imshow`
Displays a matrix in a window.

**Syntax:**
```tcl
imshow window_name mat
```

**Parameters:**
- `window_name`: Window title
- `mat`: Matrix to display

**Example:**
```tcl
opencv::imshow "My Image" $img
```

#### `wait_key` / `waitKey`
Waits for a key press.

**Syntax:**
```tcl
wait_key delay
```

**Parameters:**
- `delay`: Delay in milliseconds (0 = wait indefinitely)

**Returns:** Key code pressed

**Example:**
```tcl
set key [opencv::wait_key 0]
```

#### `destroy_all_windows` / `destroyAllWindows`
Closes all OpenCV windows.

**Syntax:**
```tcl
destroy_all_windows
```

## Image Processing

### `gaussian_blur` / `gaussianBlur`
Applies Gaussian blur to an image.

**Syntax:**
```tcl
gaussian_blur src ksize_x ksize_y ?sigma_x?
```

**Parameters:**
- `src`: Source matrix
- `ksize_x`: Kernel width (must be odd)
- `ksize_y`: Kernel height (must be odd)
- `sigma_x`: Gaussian sigma (default: 0.0)

**Returns:** Blurred matrix

**Example:**
```tcl
set blurred [opencv::gaussian_blur $img 15 15 2.0]
```

### `cvt_color` / `cvtColor`
Converts between color spaces.

**Syntax:**
```tcl
cvt_color src code
```

**Parameters:**
- `src`: Source matrix
- `code`: Color conversion code

**Returns:** Converted matrix

**Example:**
```tcl
set gray [opencv::cvt_color $img $opencv::COLOR_BGR2GRAY]
```

### `threshold`
Applies threshold to an image.

**Syntax:**
```tcl
threshold src thresh maxval
```

**Parameters:**
- `src`: Source matrix
- `thresh`: Threshold value
- `maxval`: Maximum value

**Returns:** Thresholded matrix

**Example:**
```tcl
set binary [opencv::threshold $gray 128.0 255.0]
```

### `canny`
Performs Canny edge detection.

**Syntax:**
```tcl
canny src threshold1 ?threshold2?
```

**Parameters:**
- `src`: Source matrix
- `threshold1`: First threshold
- `threshold2`: Second threshold (default: threshold1 * 2)

**Returns:** Edge matrix

**Example:**
```tcl
set edges [opencv::canny $gray 50.0 150.0]
```

### `resize`
Resizes an image.

**Syntax:**
```tcl
resize src size ?interpolation?
```

**Parameters:**
- `src`: Source matrix
- `size`: New size as `{width height}`
- `interpolation`: Interpolation method (default: `INTER_LINEAR`)

**Returns:** Resized matrix

**Example:**
```tcl
set resized [opencv::resize $img [list 320 240]]
```

### `flip`
Flips an image.

**Syntax:**
```tcl
flip src flipCode
```

**Parameters:**
- `src`: Source matrix
- `flipCode`: Flip direction (0=vertical, 1=horizontal, -1=both)

**Returns:** Flipped matrix

**Example:**
```tcl
set flipped [opencv::flip $img $opencv::FLIP_HORIZONTAL]
```

## Video Operations

### `video_capture_create` / `videoCaptureCreate`
Creates a video capture object.

**Syntax:**
```tcl
video_capture_create source ?name?
```

**Parameters:**
- `source`: Camera device number or video file path
- `name`: Optional capture name

**Returns:** Capture identifier

**Example:**
```tcl
set cap [opencv::video_capture_create 0 "my_camera"]
```

### `video_capture_read` / `videoCaptureRead`
Reads a frame from video capture.

**Syntax:**
```tcl
video_capture_read cap_name
```

**Parameters:**
- `cap_name`: Capture identifier

**Returns:** Frame matrix

**Example:**
```tcl
set frame [opencv::video_capture_read $cap]
```

### `video_capture_release` / `videoCaptureRelease`
Releases a video capture.

**Syntax:**
```tcl
video_capture_release cap_name
```

**Parameters:**
- `cap_name`: Capture identifier

### `video_writer_create` / `videoWriterCreate`
Creates a video writer.

**Syntax:**
```tcl
video_writer_create filename fourcc fps size ?name?
```

**Parameters:**
- `filename`: Output video file
- `fourcc`: Video codec (e.g., `FOURCC_MJPG`)
- `fps`: Frames per second
- `size`: Video size as `{width height}`
- `name`: Optional writer name

**Returns:** Writer identifier

**Example:**
```tcl
set writer [opencv::video_writer_create "output.avi" $opencv::FOURCC_MJPG 30.0 [list 640 480]]
```

### `video_writer_write` / `videoWriterWrite`
Writes a frame to video.

**Syntax:**
```tcl
video_writer_write writer_name frame
```

**Parameters:**
- `writer_name`: Writer identifier
- `frame`: Frame matrix to write

### `video_writer_release` / `videoWriterRelease`
Releases a video writer.

**Syntax:**
```tcl
video_writer_release writer_name
```

**Parameters:**
- `writer_name`: Writer identifier

## Drawing Functions

### `line`
Draws a line on an image.

**Syntax:**
```tcl
line img pt1 pt2 color
```

**Parameters:**
- `img`: Image matrix
- `pt1`: Start point as `{x y}`
- `pt2`: End point as `{x y}`
- `color`: Color as `{b g r}`

**Returns:** Modified image matrix

**Example:**
```tcl
set img [opencv::line $img [list 10 10] [list 100 100] [list 255 0 0]]
```

### `rectangle`
Draws a rectangle on an image.

**Syntax:**
```tcl
rectangle img pt1 pt2 ?color?
```

**Parameters:**
- `img`: Image matrix
- `pt1`: Top-left corner as `{x y}`
- `pt2`: Bottom-right corner as `{x y}`
- `color`: Optional color (default: white)

**Returns:** Modified image matrix

### `circle`
Draws a circle on an image.

**Syntax:**
```tcl
circle img center radius ?color?
```

**Parameters:**
- `img`: Image matrix
- `center`: Center point as `{x y}`
- `radius`: Circle radius
- `color`: Optional color (default: white)

**Returns:** Modified image matrix

### `put_text` / `putText`
Draws text on an image.

**Syntax:**
```tcl
put_text img text org ?color?
```

**Parameters:**
- `img`: Image matrix
- `text`: Text string
- `org`: Origin point as `{x y}`
- `color`: Optional color (default: white)

**Returns:** Modified image matrix

## Feature Detection

### `good_features_to_track` / `goodFeaturesToTrack`
Detects good features to track.

**Syntax:**
```tcl
good_features_to_track img ?maxCorners? ?qualityLevel?
```

**Parameters:**
- `img`: Input image
- `maxCorners`: Maximum number of corners (default: 25)
- `qualityLevel`: Quality level (default: 0.01)

**Returns:** List of corner points

**Example:**
```tcl
set corners [opencv::good_features_to_track $img 50 0.01]
```

### `corner_harris` / `cornerHarris`
Performs Harris corner detection.

**Syntax:**
```tcl
corner_harris img ?blockSize? ?ksize?
```

**Parameters:**
- `img`: Input image
- `blockSize`: Block size (default: 2)
- `ksize`: Kernel size (default: 3)

**Returns:** Harris response matrix

## Constants

### Color Space Conversion
- `COLOR_BGR2GRAY`: BGR to grayscale
- `COLOR_RGB2GRAY`: RGB to grayscale
- `COLOR_BGR2HSV`: BGR to HSV
- `COLOR_HSV2BGR`: HSV to BGR
- `COLOR_BGR2RGB`: BGR to RGB
- `COLOR_RGB2BGR`: RGB to BGR

### Matrix Types
- `CV_8UC1`: 8-bit unsigned, 1 channel
- `CV_8UC3`: 8-bit unsigned, 3 channels
- `CV_32FC1`: 32-bit float, 1 channel
- `CV_64FC1`: 64-bit float, 1 channel

### Threshold Types
- `THRESH_BINARY`: Binary threshold
- `THRESH_BINARY_INV`: Inverted binary threshold
- `THRESH_TRUNC`: Truncated threshold
- `THRESH_TOZERO`: To zero threshold
- `THRESH_TOZERO_INV`: Inverted to zero threshold

### Interpolation Methods
- `INTER_NEAREST`: Nearest neighbor
- `INTER_LINEAR`: Linear interpolation
- `INTER_CUBIC`: Cubic interpolation
- `INTER_AREA`: Area interpolation
- `INTER_LANCZOS4`: Lanczos interpolation

### Flip Codes
- `FLIP_HORIZONTAL`: Horizontal flip
- `FLIP_VERTICAL`: Vertical flip
- `FLIP_BOTH`: Both directions

### Video Codecs
- `FOURCC_MJPG`: Motion JPEG
- `FOURCC_MP4V`: MPEG-4
- `FOURCC_XVID`: XVID
- `FOURCC_H264`: H.264

## Convenience Procedures

The bindings also provide convenience procedures in the `opencv` namespace:

- `opencv::create_mat`: Wrapper for `mat_create`
- `opencv::load_image`: Wrapper for `imread`
- `opencv::save_image`: Wrapper for `imwrite`
- `opencv::show_image`: Wrapper for `imshow`
- `opencv::wait_for_key`: Wrapper for `wait_key`
- `opencv::blur_image`: Wrapper for `gaussian_blur`
- `opencv::convert_color`: Wrapper for `cvt_color`
- `opencv::apply_threshold`: Wrapper for `threshold`
- `opencv::detect_edges`: Wrapper for `canny`
- `opencv::resize_image`: Wrapper for `resize`
- `opencv::flip_image`: Wrapper for `flip`
- `opencv::create_video_capture`: Wrapper for `video_capture_create`
- `opencv::read_frame`: Wrapper for `video_capture_read`
- `opencv::release_capture`: Wrapper for `video_capture_release`
- `opencv::create_video_writer`: Wrapper for `video_writer_create`
- `opencv::write_frame`: Wrapper for `video_writer_write`
- `opencv::release_writer`: Wrapper for `video_writer_release`
- `opencv::draw_line`: Wrapper for `line`
- `opencv::draw_rectangle`: Wrapper for `rectangle`
- `opencv::draw_circle`: Wrapper for `circle`
- `opencv::draw_text`: Wrapper for `put_text`
- `opencv::find_corners`: Wrapper for `good_features_to_track`
- `opencv::harris_corners`: Wrapper for `corner_harris`

## Error Handling

All functions return appropriate error messages when operations fail. Common error conditions include:

- Invalid matrix types
- File not found for image loading
- Invalid dimensions
- Memory allocation failures
- Video device/file access errors

## Memory Management

Matrices are automatically managed by the bindings. When you destroy a matrix using `mat_destroy`, the associated memory is freed. Video captures and writers should be released using their respective release functions.

## Performance Notes

- Matrix operations are performed in-place when possible
- Large images may require significant memory
- Video processing can be CPU-intensive
- Consider using smaller image sizes for real-time applications 