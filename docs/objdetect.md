# OpenCV Tcl Objdetect Module

This document describes the Tcl commands available in the `::opencv::objdetect` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| detectMultiScale | Detect objects using cascade | image <mat> cascadePath <string> | Returns list of rects |
| hogCreate | Create HOGDescriptor handle | none | Returns handle |
| hogSetSvmDetector | Set SVM detector for HOG | hog_handle <handle> detectorType <string> | detectorType: "default" or "daimler" |
| hogDetect | Detect objects with HOG | hog_handle <handle> img <mat> | Returns list of points |
| hogDetectMultiScale | Detect objects with HOG (multi-scale) | hog_handle <handle> img <mat> | Returns list of rects |
| qrCodeCreate | Create QRCodeDetector handle | none | Returns handle |
| qrCodeDetect | Detect QR code | qr_handle <handle> img <mat> | Returns {found points} |
| qrCodeDecode | Decode QR code | qr_handle <handle> img <mat> points <list> | Returns string |
| qrCodeDetectAndDecode | Detect and decode QR code | qr_handle <handle> img <mat> | Returns {decoded points} |
| groupRectangles | Group rectangles | rects <list> groupThreshold <int> eps <float> | Returns list of rects |
| detectMultiScaleAdv | Advanced detectMultiScale | image <mat> cascadePath <string> ?scaleFactor <float>? ?minNeighbors <int>? ?minSize <list>? | Returns list of rects |

## Usage Examples

```tcl
# Create a HOGDescriptor handle
set hog [::opencv::objdetect::hogCreate]
::opencv::objdetect::hogSetSvmDetector $hog default

# Detect objects in an image
set rects [::opencv::objdetect::hogDetectMultiScale $hog $img]

# Create a QRCodeDetector handle
set qr [::opencv::objdetect::qrCodeCreate]
set result [::opencv::objdetect::qrCodeDetectAndDecode $qr $img]
```

See the test script `tests/test_opencv_objdetect.tcl` for more usage patterns and error handling examples. 