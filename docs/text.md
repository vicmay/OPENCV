# OpenCV Tcl Text Module

This document describes the Tcl commands available in the `::opencv::text` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createERFilterNM1 | Create ERFilterNM1 | -filename <str> | Returns handle |
| createOCRTesseract | Create OCRTesseract | none | Returns handle |
| createOCRHMMDecoder | Create OCRHMMDecoder | -filename <str> -transition <mat> -emission <mat> -mode <int> -classifier <int> | Returns handle |
| createOCRBeamSearchDecoder | Create OCRBeamSearchDecoder | -filename <str> -transition <mat> -emission <mat> -mode <int> -classifier <int> | Returns handle |
| createTextDetector | Not available in OpenCV 4.6.0 | none | Returns error |

## Usage Examples

```tcl
# Create an OCRTesseract handle
set ocr [::opencv::text::createOCRTesseract]
```

See the test script `tests/test_opencv_text.tcl` for more usage patterns and error handling examples. 