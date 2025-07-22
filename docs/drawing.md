# OpenCV Tcl Drawing Module

This document describes the Tcl commands available in the `::opencv::drawing` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| line | Draw a line | -mat <handle> -pt1 <list> -pt2 <list> -color <list> ?-thickness <int>? | |
| rectangle | Draw a rectangle | -mat <handle> -pt1 <list> -pt2 <list> -color <list> ?-thickness <int>? | |
| circle | Draw a circle | -mat <handle> -center <list> -radius <int> -color <list> ?-thickness <int>? | |
| ellipse | Draw an ellipse | -mat <handle> -center <list> -axes <list> -angle <float> -startAngle <float> -endAngle <float> -color <list> ?-thickness <int>? | |
| putText | Draw text | -mat <handle> -text <string> -org <list> -font <int> -scale <float> -color <list> ?-thickness <int>? | |
| polylines | Draw polylines | -mat <handle> -points <list> -isClosed <int> -color <list> ?-thickness <int>? | |
| fillPoly | Fill polygons | -mat <handle> -points <list> -color <list> | |
| drawMarker | Draw marker | -mat <handle> -position <list> -color <list> ?-markerType <int>? ?-size <int>? ?-thickness <int>? | |
| arrowedLine | Draw arrowed line | -mat <handle> -pt1 <list> -pt2 <list> -color <list> ?-thickness <int>? | |
| fillConvexPoly | Fill convex polygon | -mat <handle> -points <list> -color <list> | |
| drawContours | Draw contours | -mat <handle> -contours <list> -contourIdx <int> -color <list> ?-thickness <int>? | |
| drawChessboardCorners | Draw chessboard corners | -mat <handle> -patternSize <list> -corners <list> -patternWasFound <int> | |
| drawKeypoints | Draw keypoints | -mat <handle> -keypoints <list> -out_mat <handle> -color <list> ?-flags <int>? | |
| drawMatches | Draw matches | -img1 <handle> -keypoints1 <list> -img2 <handle> -keypoints2 <list> -matches <list> -out_mat <handle> -color <list> ?-flags <int>? | |

## Usage Examples

```tcl
# Draw a red line
::opencv::drawing::line -mat $mat -pt1 {10 10} -pt2 {100 100} -color {255 0 0}

# Draw a filled rectangle
::opencv::drawing::rectangle -mat $mat -pt1 {20 20} -pt2 {80 80} -color {0 255 0} -thickness -1

# Draw text
::opencv::drawing::putText -mat $mat -text "Hello" -org {50 50} -font 0 -scale 1.0 -color {0 0 255}
```

See the test script `tests/test_opencv_drawing.tcl` for more usage patterns and error handling examples. 