# OpenCV Tcl Aruco Module

This document describes the Tcl commands available in the `::opencv::aruco` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| getPredefinedDictionary | Get a predefined dictionary | -dictId <int> | Returns dict handle |
| drawMarker | Draw a marker | -dictHandle <handle> -id <int> -sidePixels <int> | |
| detectMarkers | Detect markers in image | -image <mat> -dictHandle <handle> | Returns corners, ids |
| drawDetectedMarkers | Draw detected markers | -image <mat> -corners <list> -ids <list> | |
| estimatePoseSingleMarkers | Estimate pose of single markers | -corners <list> -markerLength <float> -cameraMatrix <mat> | Returns rvecs, tvecs |
| estimatePoseBoard | Estimate pose of board | -corners <list> -ids <list> -boardHandle <handle> -cameraMatrix <mat> -distCoeffs <mat> | Returns rvec, tvec |
| refineDetectedMarkers | Refine detected markers | -image <mat> -boardHandle <handle> -detectedCorners <list> -detectedIds <list> -rejectedCorners <list> -cameraMatrix <mat> -distCoeffs <mat> | |
| createGridBoard | Create a grid board | -markersX <int> -markersY <int> -markerLength <float> -markerSeparation <float> -dictHandle <handle> | Returns board handle |

## Usage Examples

```tcl
# Get a predefined dictionary
set dict [::opencv::aruco::getPredefinedDictionary -dictId 0]

# Draw a marker
::opencv::aruco::drawMarker -dictHandle $dict -id 23 -sidePixels 200
```

See the test script `tests/test_opencv_aruco.tcl` for more usage patterns and error handling examples. 