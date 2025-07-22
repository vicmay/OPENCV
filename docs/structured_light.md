# OpenCV Tcl Structured Light Module

This document describes the Tcl commands available in the `::opencv::structuredLight` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createGrayCodePattern | Create GrayCodePattern handle | -params <dict: width, height> | Returns handle |
| createSinusoidalPattern | Create SinusoidalPattern handle | -params <dict: width, height> | Returns handle |
| grayCodePatternGenerate | Generate GrayCode patterns | -handle <handle> | Returns list of matrices |
| sinusoidalPatternGenerate | Generate Sinusoidal patterns | -handle <handle> | Returns list of matrices |
| grayCodePatternSetWhiteThreshold | Set white threshold | -handle <handle> -value <int> | |
| grayCodePatternSetBlackThreshold | Set black threshold | -handle <handle> -value <int> | |
| grayCodePatternGetImagesForShadowMasks | Get images for shadow masks | -handle <handle> | Returns {black white} |
| sinusoidalPatternUnwrapPhaseMap | Unwrap phase map | -handle <handle> -wrappedPhaseMap <mat> -camSize <list: w h> ?-shadowMask <mat>? | Returns matrix |
| grayCodePatternRelease | Release GrayCodePattern handle | -handle <handle> | |
| sinusoidalPatternRelease | Release SinusoidalPattern handle | -handle <handle> | |

## Usage Examples

```tcl
# Create a GrayCodePattern handle
set params [dict create width 640 height 480]
set gray [::opencv::structuredLight::createGrayCodePattern -params $params]

# Generate patterns
set patterns [::opencv::structuredLight::grayCodePatternGenerate -handle $gray]

# Release handle
::opencv::structuredLight::grayCodePatternRelease -handle $gray
```

See the test script `tests/test_opencv_structured_light.tcl` for more usage patterns and error handling examples. 