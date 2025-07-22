# OpenCV Tcl Highgui Module

This document describes the Tcl commands available in the `::opencv::highgui` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| imshow | Show image in window | -windowName <str> -mat <handle> | |
| waitKey | Wait for key press | -delay <int> | Returns key code |
| destroyAllWindows | Destroy all windows | none | |
| destroyWindow | Destroy window | windowName <str> | |
| moveWindow | Move window | -windowName <str> -x <int> -y <int> | |
| resizeWindow | Resize window | -windowName <str> -width <int> -height <int> | |
| setWindowTitle | Set window title | -windowName <str> -title <str> | |
| namedWindow | Create named window | -windowName <str> | |
| setWindowProperty | Set window property | -windowName <str> -propId <int> -propValue <float> | |
| getWindowProperty | Get window property | -windowName <str> -propId <int> | Returns float |
| createTrackbar | Create trackbar | -trackbarName <str> -windowName <str> -maxValue <int> | |
| setTrackbarPos | Set trackbar position | -trackbarName <str> -windowName <str> -pos <int> | |
| getTrackbarPos | Get trackbar position | -trackbarName <str> -windowName <str> | Returns int |
| setMouseCallback | Set mouse callback | -windowName <str> | |
| selectROI | Select ROI | -windowName <str> -img <handle> | Returns ROI |
| selectROIs | Select multiple ROIs | -windowName <str> -img <handle> | Returns list of ROIs |

## Usage Examples

```tcl
# Show an image
::opencv::highgui::imshow -windowName "MyWindow" -mat $mat

# Wait for a key
set key [::opencv::highgui::waitKey -delay 0]
```

See the test script `tests/test_opencv_highgui.tcl` for more usage patterns and error handling examples. 