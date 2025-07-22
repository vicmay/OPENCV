# OpenCV Tcl Bioinspired Module

This document describes the Tcl commands available in the `::opencv::bioinspired` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createRetina | Create a Retina handle | -inputSize {width height} [options] | Returns handle name. Options: -colorMode, -colorSamplingMethod, -useRetinaLogSampling, -reductionFactor, -samplingStrength |
| retinaRun | Run retina processing | -handle <handle> -input <mat> | |
| retinaGetParvo | Get Parvo output | -handle <handle> | Returns mat |
| retinaGetMagno | Get Magno output | -handle <handle> | Returns mat |
| retinaClearBuffers | Clear retina buffers | -handle <handle> | |
| retinaGetInputSize | Get input size | -handle <handle> | Returns {width height} |
| retinaGetOutputSize | Get output size | -handle <handle> | Returns {width height} |
| retinaPrintSetup | Print retina setup | -handle <handle> | Returns string |
| retinaGetParameters | Not yet implemented | -handle <handle> | Returns error |
| info | Module info (skeleton) | none | Returns error (skeleton only) |
| retinaApplyFastToneMapping | Apply fast tone mapping | -handle <handle> -input <mat> | Returns mat |
| retinaGetParvoRAW | Get Parvo RAW output | -handle <handle> | Returns mat |
| retinaGetMagnoRAW | Get Magno RAW output | -handle <handle> | Returns mat |
| retinaSetup | Setup retina from file | -handle <handle> -file <path> | |
| retinaWrite | Write retina setup to file | -handle <handle> -file <path> | |
| retinaActivateContoursProcessing | Activate contours processing | -handle <handle> -activate <bool> | |
| retinaActivateMovingContoursProcessing | Activate moving contours processing | -handle <handle> -activate <bool> | |
| retinaSetColorSaturation | Set color saturation | -handle <handle> -saturate <bool> [-value <float>] | |
| retinaSetupOPLandIPLParvoChannel | Setup OPL and IPL Parvo channel | -handle <handle> [options] | All other args optional |
| retinaSetupIPLMagnoChannel | Setup IPL Magno channel | -handle <handle> [options] | All other args optional |

## Usage Examples

```tcl
# Create a retina handle
set handle [::opencv::bioinspired::createRetina -inputSize [list 64 64]]

# Run retina processing
::opencv::bioinspired::retinaRun -handle $handle -input $mat

# Get Parvo output
set parvo [::opencv::bioinspired::retinaGetParvo -handle $handle]
```

See the test script `tests/test_opencv_bioinspired.tcl` for more usage patterns and error handling examples. 