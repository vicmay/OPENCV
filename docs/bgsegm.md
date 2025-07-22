# OpenCV Tcl BGSEGM Module

This document describes the Tcl commands available in the `::opencv::bgsegm` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createBackgroundSubtractorMOG | Create MOG background subtractor handle | ?-history <int>? ?-nmixtures <int>? ?-backgroundRatio <float>? ?-noiseSigma <float>? | Returns handle |
| createBackgroundSubtractorGMG | Create GMG background subtractor handle | none | Returns handle |
| createBackgroundSubtractorCNT | Create CNT background subtractor handle | none | Returns handle |
| createBackgroundSubtractorGSOC | Create GSOC background subtractor handle | none | Returns handle |
| createBackgroundSubtractorLSBP | Create LSBP background subtractor handle | none | Returns handle |
| apply | Apply background subtractor | -handle <handle> -image <mat> | Returns mask |
| getBackgroundImage | Get background image | -handle <handle> | Returns matrix |
| clear | Clear background subtractor state | -handle <handle> | Returns 1 |

## Usage Examples

```tcl
# Create a MOG background subtractor
set mog [::opencv::bgsegm::createBackgroundSubtractorMOG]

# Apply to an image
set mask [::opencv::bgsegm::apply -handle $mog -image $img]

# Get background image
set bg [::opencv::bgsegm::getBackgroundImage -handle $mog]

# Clear state
::opencv::bgsegm::clear -handle $mog
```

See the test script `tests/test_opencv_bgsegm.tcl` for more usage patterns and error handling examples. 