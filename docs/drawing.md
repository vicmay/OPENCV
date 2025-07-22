# OpenCV Tcl Drawing Module

This document describes the Tcl commands available in the `::opencv::drawing` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| line | Draw a line | -mat <handle> -pt1 <list> -pt2 <list> -color <list> [-thickness <int>] | |
| rectangle | Draw a rectangle | -mat <handle> -pt1 <list> -pt2 <list> -color <list> [-thickness <int>] | |
| circle | Draw a circle | -mat <handle> -center <list> -radius <int> -color <list> [-thickness <int>] | |
| ellipse | Draw an ellipse | -mat <handle> -center <list> -axes <list> -angle <float> -startAngle <float> -endAngle <float> -color <list> [-thickness <int>] | |
| putText | Draw text | -mat <handle> -text <str> -org <list> -font <int> -scale <float> -color <list> [-thickness <int>] | |
| polylines | Draw polylines | -mat <handle> -pts <list> -color <list> [-thickness <int>] | |
| fillPoly | Fill polygons | -mat <handle> -pts <list> -color <list> | |
| drawMarker | Draw marker | -mat <handle> -position <list> -color <list> | |
| arrowedLine | Draw arrowed line | -mat <handle> -pt1 <list> -pt2 <list> -color <list> [-thickness <int>] | |
| fillConvexPoly | Fill convex polygon | -mat <handle> -pts <list> -color <list> | |
| drawContours | Draw contours | -mat <handle> -contours <list> -color <list> | |
| drawChessboardCorners | Draw chessboard corners | -mat <handle> -patternSize <list> -corners <list> | |
| drawKeypoints | Draw keypoints | -mat <handle> -keypoints <list> -color <list> | |
| drawMatches | Draw matches | -img1 <handle> -keypoints1 <list> -img2 <handle> -keypoints2 <list> -matches1to2 <list> -outImg <handle> | |

## Usage Examples

```tcl
# Draw a red line
::opencv::drawing::line -mat $mat -pt1 {10 10} -pt2 {100 100} -color {255 0 0}
```

See the test script `tests/test_opencv_drawing.tcl` for more usage patterns and error handling examples. 