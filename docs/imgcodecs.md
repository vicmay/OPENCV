# OpenCV Tcl Imgcodecs Module

This document describes the Tcl commands available in the `::opencv::imgcodecs` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| imread | Read image from file | -filename <str> [-flags <int>] | Returns mat handle |
| imwrite | Write image to file | -filename <str> -mat <handle> | Returns boolean |
| imdecode | Decode image from bytes | -byte_array <bytearray> -flags <int> | Returns mat handle |
| imencode | Encode image to bytes | -ext <str> -mat <handle> | Returns bytearray |

## Usage Examples

```tcl
# Read an image
set mat [::opencv::imgcodecs::imread -filename "image.jpg"]

# Write an image
::opencv::imgcodecs::imwrite -filename "out.jpg" -mat $mat
```

See the test script `tests/test_opencv_imgcodecs.tcl` for more usage patterns and error handling examples. 