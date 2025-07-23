# OpenCV Tcl VIDEOIO Module

This document describes the Tcl commands available in the `::opencv::videoio` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| VideoCaptureCreate | Create a video capture handle | -source <int|string> | Returns cap handle |
| VideoCaptureRead | Read a frame from capture | -cap_handle <handle> | Returns mat handle |
| VideoCaptureRelease | Release video capture | -cap_handle <handle> | |
| VideoCaptureIsOpened | Check if capture is open | -cap_handle <handle> | Returns boolean |
| VideoCaptureGet | Get capture property | -cap_handle <handle> -propId <int> | Returns double |
| VideoCaptureSet | Set capture property | -cap_handle <handle> -propId <int> -value <double> | Returns boolean |
| VideoCaptureGrab | Grab next frame | -cap_handle <handle> | Returns boolean |
| VideoCaptureRetrieve | Retrieve grabbed frame | -cap_handle <handle> | Returns mat handle |
| VideoCaptureOpen | Open a video source | -cap_handle <handle> -source <int|string> | Returns boolean |
| VideoCaptureGetBackendName | Get backend name | -cap_handle <handle> | Returns string |
| VideoCaptureSetExceptionMode | Set exception mode | -cap_handle <handle> -mode <int> | |
| VideoCaptureGetExceptionMode | Get exception mode | -cap_handle <handle> | Returns int |
| VideoWriterCreate | Create a video writer handle | -filename <string> -fourcc <int> -fps <double> -width <int> -height <int> | Returns writer handle |
| VideoWriterWrite | Write frame to video | -writer_handle <handle> -mat_handle <handle> | |
| VideoWriterRelease | Release video writer | -writer_handle <handle> | |
| VideoWriterIsOpened | Check if writer is open | -writer_handle <handle> | Returns boolean |
| VideoWriterOpen | Open video writer | -writer_handle <handle> -filename <string> -fourcc <int> -fps <double> -width <int> -height <int> | Returns boolean |
| VideoWriterGetBackendName | Get backend name | -writer_handle <handle> | Returns string |

## Usage Examples

```tcl
# Open a video file for reading
set cap [::opencv::videoio::VideoCaptureCreate -source "input.mp4"]

# Read a frame
set frame [::opencv::videoio::VideoCaptureRead -cap_handle $cap]

# Get frame width
set width [::opencv::videoio::VideoCaptureGet -cap_handle $cap -propId 3]

# Release capture
::opencv::videoio::VideoCaptureRelease -cap_handle $cap

# Create a video writer
set writer [::opencv::videoio::VideoWriterCreate -filename "out.mp4" -fourcc 1196444237 -fps 30.0 -width 640 -height 480]

# Write a frame
::opencv::videoio::VideoWriterWrite -writer_handle $writer -mat_handle $frame

# Release writer
::opencv::videoio::VideoWriterRelease -writer_handle $writer
``` 