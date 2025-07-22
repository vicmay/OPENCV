# OpenCV Tcl Stitching Module

This document describes the Tcl commands available in the `::opencv::stitching` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| stitchImages | Stitch images into a panorama | -images <list of mats> | Returns panorama matrix |
| stitcherCreate | Create a Stitcher handle | ?-mode <int>? | Returns handle |
| stitcherDestroy | Destroy a Stitcher handle | -handle <handle> | |
| stitcherSetMode | Set mode for Stitcher | -handle <handle> -mode <int> | |
| stitcherEstimateTransform | Estimate transform for images | -handle <handle> -images <list of mats> | Returns status code |
| stitcherComposePanorama | Compose panorama from images | -handle <handle> ?-images <list of mats>? | Returns panorama matrix |
| stitcherStatus | Check if Stitcher handle is valid | -handle <handle> | Returns 1 if valid |

## Usage Examples

```tcl
# Create a Stitcher handle
set st [::opencv::stitching::stitcherCreate]

# Stitch images directly
set pano [::opencv::stitching::stitchImages -images [list $img1 $img2]]

# Use handle-based workflow
::opencv::stitching::stitcherSetMode -handle $st -mode 0
set status [::opencv::stitching::stitcherEstimateTransform -handle $st -images [list $img1 $img2]]
set pano [::opencv::stitching::stitcherComposePanorama -handle $st]
::opencv::stitching::stitcherDestroy -handle $st
```

See the test script `tests/test_opencv_stitching.tcl` for more usage patterns and error handling examples. 