# OpenCV Tcl Core Module

This document describes the Tcl commands available in the `::opencv::core` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| matCreate | Create a matrix | -rows <int> -cols <int> -type <int> [-name <str>] | Returns mat handle |
| matDestroy | Destroy a matrix | -mat <handle> | |
| clone | Clone a matrix | -src <handle> | Returns mat handle |
| zeros | Create a matrix of zeros | -rows <int> -cols <int> -type <int> | Returns mat handle |
| ones | Create a matrix of ones | -rows <int> -cols <int> -type <int> | Returns mat handle |
| eye | Create an identity matrix | -rows <int> -cols <int> -type <int> | Returns mat handle |
| add | Add two matrices | -src1 <handle> -src2 <handle> | Returns mat handle |
| subtract | Subtract two matrices | -src1 <handle> -src2 <handle> | Returns mat handle |
| multiply | Multiply two matrices | -src1 <handle> -src2 <handle> | Returns mat handle |
| divide | Divide two matrices | -src1 <handle> -src2 <handle> | Returns mat handle |
| absdiff | Absolute difference | -src1 <handle> -src2 <handle> | Returns mat handle |
| bitwiseAnd | Bitwise AND | -src1 <handle> -src2 <handle> | Returns mat handle |
| bitwiseOr | Bitwise OR | -src1 <handle> -src2 <handle> | Returns mat handle |
| bitwiseXor | Bitwise XOR | -src1 <handle> -src2 <handle> | Returns mat handle |
| bitwiseNot | Bitwise NOT | -src <handle> | Returns mat handle |
| minMaxLoc | Min/max location | -src <handle> | Returns list |
| transpose | Transpose a matrix | -src <handle> | Returns mat handle |
| flip | Flip a matrix | -src <handle> -flipCode <int> | Returns mat handle |
| copyTo | Copy matrix | -src <handle> -dst <handle> | |
| addScalar | Add scalar | -src <handle> -scalar <list> | Returns mat handle |
| multiplyScalar | Multiply by scalar | -src <handle> -scalar <list> | Returns mat handle |
| dot | Dot product | -src1 <handle> -src2 <handle> | Returns float |
| norm | Norm of matrix | -src <handle> | Returns float |
| sum | Sum of elements | -src <handle> | Returns list |
| mean | Mean of elements | -src <handle> | Returns list |
| meanStdDev | Mean and stddev | -src <handle> | Returns list |
| countNonZero | Count non-zero elements | -src <handle> | Returns int |
| convertTo | Convert type | -src <handle> -rtype <int> | Returns mat handle |
| setTo | Set all elements | -src <handle> -value <list> | |
| setIdentity | Set to identity | -src <handle> | |
| reshape | Reshape matrix | -src <handle> -newshape <list> | Returns mat handle |
| roi | Region of interest | -src <handle> -rect <list> | Returns mat handle |
| compare | Compare matrices | -src1 <handle> -src2 <handle> -cmpop <int> | Returns mat handle |
| inRange | In range | -src <handle> -lowerb <list> -upperb <list> | Returns mat handle |
| hconcat | Horizontal concat | -src1 <handle> -src2 <handle> | Returns mat handle |
| vconcat | Vertical concat | -src1 <handle> -src2 <handle> | Returns mat handle |
| matInfo | Matrix info | -mat <handle> | Returns string |
| matAt | Matrix element at index | -mat <handle> -index <list> | Returns value |
| repeat | Repeat matrix | -src <handle> -ny <int> -nx <int> | Returns mat handle |
| range | Range | -start <int> -end <int> | Returns mat handle |
| diag | Diagonal | -src <handle> | Returns mat handle |
| trace | Trace | -src <handle> | Returns float |
| matSet | Set matrix element | -mat <handle> -index <list> -value <value> | |

## Usage Examples

```tcl
# Create a matrix
set mat [::opencv::core::matCreate -rows 10 -cols 10 -type 0]

# Add two matrices
set result [::opencv::core::add -src1 $mat -src2 $mat]
```

See the test script `tests/test_opencv_core.tcl` for more usage patterns and error handling examples. 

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