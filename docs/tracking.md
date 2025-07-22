# OpenCV Tcl Tracking Module

This document describes the Tcl commands available in the `::opencv::tracking` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createKCF | Create KCF tracker handle | none | Returns handle |
| createMIL | Create MIL tracker handle | none | Returns handle |
| createCSRT | Create CSRT tracker handle | none | Returns handle |
| createKalman | Create Kalman filter handle | none | Returns handle |
| kalmanInit | Initialize Kalman filter | -handle <handle> -dynamParams <int> -measureParams <int> ?-controlParams <int>? ?-type <int>? | |
| kalmanPredict | Predict with Kalman filter | -handle <handle> ?-control <mat>? | Returns matrix |
| kalmanCorrect | Correct with Kalman filter | -handle <handle> -measurement <mat> | Returns matrix |
| bgsubCreateMOG2 | Create MOG2 background subtractor handle | none | Returns handle |
| bgsubApply | Apply background subtractor | -handle <handle> -image <mat> | Returns mask |
| bgsubGetBackgroundImage | Get background image | -handle <handle> | Returns matrix |
| trackerInit | Initialize tracker | -handle <handle> -image <mat> -rect <list: x y w h> | Returns 1 |
| trackerUpdate | Update tracker | -handle <handle> -image <mat> -rect <list: x y w h> | Returns {ok x y w h} |
| calcOpticalFlowPyrLK | Calculate optical flow (PyrLK) | -prevImg <mat> -nextImg <mat> -prevPts <list> | Returns list of points |
| calcOpticalFlowFarneback | Calculate optical flow (Farneback) | -prevImg <mat> -nextImg <mat> | Returns matrix |
| buildOpticalFlowPyramid | Build optical flow pyramid | -img <mat> | Returns list of matrices |
| estimateRigidTransform | Estimate rigid transform | -src <mat> -dst <mat> | Returns matrix |
| findTransformECC | Find transform ECC | -templateImg <mat> -inputImg <mat> | Returns {cc warpMat} |
| CamShift | CamShift tracking | -probImage <mat> -window <list: x y w h> | Returns {center.x center.y size.w size.h angle} |
| meanShift | MeanShift tracking | -probImage <mat> -window <list: x y w h> | Returns {term x y w h} |

## Usage Examples

```tcl
# Create a KCF tracker handle
set tracker [::opencv::tracking::createKCF]

# Initialize tracker
::opencv::tracking::trackerInit -handle $tracker -image $img -rect [list 10 10 100 100]

# Update tracker
set result [::opencv::tracking::trackerUpdate -handle $tracker -image $img -rect [list 10 10 100 100]]
```

See the test script `tests/test_opencv_tracking.tcl` for more usage patterns and error handling examples. 