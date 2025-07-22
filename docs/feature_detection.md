# OpenCV Tcl Features2D (Feature Detection) Module

This document describes the Tcl commands available in the `::opencv::features2d` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| cornerHarris | Harris corner detection | -img <mat> -blockSize <int> -ksize <int> | Returns matrix |
| siftCreate | Create SIFT detector handle | none | Returns handle |
| orbCreate | Create ORB detector handle | none | Returns handle |
| briskCreate | Create BRISK detector handle | none | Returns handle |
| akazeCreate | Create AKAZE detector handle | none | Returns handle |
| fastCreate | Create FAST detector handle | none | Returns handle |
| detectKeypoints | Detect keypoints using detector handle | -detector_handle <handle> -img <mat> | Returns list of keypoints |
| computeDescriptors | Compute descriptors for keypoints | -detector_handle <handle> -img <mat> -keypoints <list> | Returns matrix |
| detectAndCompute | Detect keypoints and compute descriptors | -detector_handle <handle> -img <mat> | Returns list: {keypoints descriptors} |
| bfMatcherCreate | Create BFMatcher handle | none | Returns handle |
| bfMatcherMatch | Match descriptors | -matcher_handle <handle> -desc1 <mat> -desc2 <mat> | Returns list of matches |
| bfMatcherKnnMatch | KNN match descriptors | -matcher_handle <handle> -desc1 <mat> -desc2 <mat> -k <int> | Returns list of match groups |

## Usage Examples

```tcl
# Create a SIFT detector handle
set sift [::opencv::features2d::siftCreate]

# Detect keypoints in an image
set keypoints [::opencv::features2d::detectKeypoints -detector_handle $sift -img $mat]

# Compute descriptors for keypoints
set desc [::opencv::features2d::computeDescriptors -detector_handle $sift -img $mat -keypoints $keypoints]

# Create a brute-force matcher
set matcher [::opencv::features2d::bfMatcherCreate]

# Match descriptors between two images
set matches [::opencv::features2d::bfMatcherMatch -matcher_handle $matcher -desc1 $desc1 -desc2 $desc2]
```

See the test script `tests/test_opencv_feature_detection.tcl` for more usage patterns and error handling examples. 