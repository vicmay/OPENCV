# OpenCV Tcl Face Module

This document describes the Tcl commands available in the `::opencv::face` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createLBPHFaceRecognizer | Create LBPH face recognizer | [-radius <int>] [-neighbors <int>] [-grid_x <int>] [-grid_y <int>] [-threshold <float>] | Returns handle |
| createEigenFaceRecognizer | Create Eigen face recognizer | [-num_components <int>] [-threshold <float>] | Returns handle |
| createFisherFaceRecognizer | Create Fisher face recognizer | [-num_components <int>] [-threshold <float>] | Returns handle |
| createFacemarkLBF | Create FacemarkLBF handle | none | Returns handle |
| createFacemarkAAM | Create FacemarkAAM handle | none | Returns handle |
| createFacemarkKazemi | Create FacemarkKazemi handle | none | Returns handle |
| createMACE | Create MACE handle | none | Returns handle |

## Usage Examples

```tcl
# Create a LBPH face recognizer
set lbph [::opencv::face::createLBPHFaceRecognizer]

# Create a FacemarkLBF handle
set facemark [::opencv::face::createFacemarkLBF]
```

See the test script `tests/test_opencv_face.tcl` for more usage patterns and error handling examples. 