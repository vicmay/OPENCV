# OpenCV Tcl BGSEGM Module

This document describes the Tcl commands available in the `::opencv::bgsegm` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createBackgroundSubtractorMOG | Create MOG background subtractor | [-history <int>] [-nmixtures <int>] [-backgroundRatio <float>] [-noiseSigma <float>] | Returns handle |
| createBackgroundSubtractorGMG | Create GMG background subtractor | none | Returns handle |
| createBackgroundSubtractorCNT | Create CNT background subtractor | none | Returns handle |
| createBackgroundSubtractorGSOC | Create GSOC background subtractor | none | Returns handle |
| createBackgroundSubtractorLSBP | Create LSBP background subtractor | none | Returns handle |
| apply | Apply background subtractor | -handle <handle> -image <mat> | Returns mask |
| getBackgroundImage | Get background image | -handle <handle> | Returns mat |
| clear | Clear background subtractor state | -handle <handle> | |

## Usage Examples

```tcl
# Create a MOG background subtractor
set bg [::opencv::bgsegm::createBackgroundSubtractorMOG]

# Apply to an image
set mask [::opencv::bgsegm::apply -handle $bg -image $mat]
```

See the test script `tests/test_opencv_bgsegm.tcl` for more usage patterns and error handling examples. 