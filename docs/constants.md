# OpenCV Tcl Constants

The following constants are available in the `opencv` namespace and can be accessed as `$opencv::CONSTANT` in Tcl scripts. These are registered by the C++ extension and do not require any additional script to be loaded.

## Color Space Conversion Codes
- COLOR_BGR2GRAY
- COLOR_RGB2GRAY
- COLOR_BGR2HSV
- COLOR_HSV2BGR
- COLOR_BGR2RGB
- COLOR_RGB2BGR

## Threshold Types
- THRESH_BINARY
- THRESH_BINARY_INV
- THRESH_TRUNC
- THRESH_TOZERO
- THRESH_TOZERO_INV

## Interpolation Methods
- INTER_NEAREST
- INTER_LINEAR
- INTER_CUBIC
- INTER_AREA
- INTER_LANCZOS4

## Flip Codes
- FLIP_HORIZONTAL
- FLIP_VERTICAL
- FLIP_BOTH

## Video Codecs
- FOURCC_MJPG
- FOURCC_MP4V
- FOURCC_XVID
- FOURCC_H264

## Matrix Types
- CV_8UC1
- CV_8UC2
- CV_8UC3
- CV_8UC4
- CV_8SC1
- CV_8SC2
- CV_8SC3
- CV_8SC4
- CV_16UC1
- CV_16UC2
- CV_16UC3
- CV_16UC4
- CV_16SC1
- CV_16SC2
- CV_16SC3
- CV_16SC4
- CV_32SC1
- CV_32SC2
- CV_32SC3
- CV_32SC4
- CV_32FC1
- CV_32FC2
- CV_32FC3
- CV_32FC4
- CV_64FC1
- CV_64FC2
- CV_64FC3
- CV_64FC4

Refer to the C++ source or this documentation for the numeric values of each constant. 