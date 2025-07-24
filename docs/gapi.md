# OpenCV Tcl G-API Module

This document describes the Tcl commands available in the `::opencv::gapi` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createGraph | Create a new G-API graph | none | Returns graph handle |
| addBlur | Add a blur operation to the graph | -graph <handle> -ksize <odd int> | Only one blur op per graph (skeleton) |
| run | Run the graph on an input image | -graph <handle> -input <mat> | Returns output mat |
| info | Get info about the G-API binding | none | |

## Usage Examples

```tcl
# Create a G-API graph
set graph [::opencv::gapi::createGraph]

# Add a blur operation
::opencv::gapi::addBlur -graph $graph -ksize 5

# Run the graph on an image
set img [::opencv::imgcodecs::imread "lena.jpg"]
set out [::opencv::gapi::run -graph $graph -input $img]
::opencv::imgcodecs::imwrite "gapi_blur_result.jpg" $out
```

See the test script `tests/test_opencv_gapi.tcl` for more usage patterns and error handling examples. 