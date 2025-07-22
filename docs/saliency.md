# OpenCV Tcl Saliency Module

This document describes the Tcl commands available in the `::opencv::saliency` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createSpectralResidual | Create a StaticSaliencySpectralResidual handle | none | Returns handle name |
| createFineGrained | Create a StaticSaliencyFineGrained handle | none | Returns handle name |
| createMotionBinWangApr2014 | Create a MotionSaliencyBinWangApr2014 handle | none | Returns handle name |
| createObjectnessBING | Create an ObjectnessBING handle | none | Returns handle name |
| info | Module info (skeleton) | none | Returns error (skeleton only) |
| spectralResidualComputeSaliency | Compute saliency map (spectral residual) | -handle <handle> -input <mat> | Returns saliency map |
| fineGrainedComputeSaliency | Compute saliency map (fine grained) | -handle <handle> -input <mat> | Returns saliency map |
| motionBinWangApr2014ComputeSaliency | Compute saliency map (motion) | -handle <handle> -input <mat> | Returns saliency map |
| objectnessBINGComputeSaliency | Compute saliency map (objectness) | -handle <handle> -input <mat> | Returns saliency map |
| spectralResidualComputeBinaryMap | Compute binary map from saliency map (spectral) | -handle <handle> -saliencyMap <mat> | Returns binary map |
| fineGrainedComputeBinaryMap | Compute binary map from saliency map (fine grained) | -handle <handle> -saliencyMap <mat> | Returns binary map |
| objectnessBINGSetTrainingPath | Set training path for ObjectnessBING | -handle <handle> -trainingPath <path> | |
| objectnessBINGSetBBResDir | Set results directory for ObjectnessBING | -handle <handle> -resultsDir <dir> | |
| objectnessBINGGetObjectnessValues | Get objectness values | -handle <handle> | Returns list of floats |
| motionBinWangApr2014SetImagesize | Set image size for motion saliency | -handle <handle> -width <int> -height <int> | |
| motionBinWangApr2014SetTrainingPath | Not available in OpenCV 4.6.0 | -handle <handle> | Returns error |
| motionBinWangApr2014SetVarThreshold | Not available in OpenCV 4.6.0 | -handle <handle> | Returns error |
| motionBinWangApr2014SetVarSigma | Not available in OpenCV 4.6.0 | -handle <handle> | Returns error |
| motionBinWangApr2014SetVarAlpha | Not available in OpenCV 4.6.0 | -handle <handle> | Returns error |
| motionBinWangApr2014SetVarBeta | Not available in OpenCV 4.6.0 | -handle <handle> | Returns error |
| motionBinWangApr2014SetVarMinArea | Not available in OpenCV 4.6.0 | -handle <handle> | Returns error |
| motionBinWangApr2014SetVarMaxArea | Not available in OpenCV 4.6.0 | -handle <handle> | Returns error |

## Usage Examples

```tcl
# Create a spectral residual saliency handle
set handle [::opencv::saliency::createSpectralResidual]

# Compute a saliency map
set saliencyMap [::opencv::saliency::spectralResidualComputeSaliency -handle $handle -input $mat]

# Compute a binary map from the saliency map
set binaryMap [::opencv::saliency::spectralResidualComputeBinaryMap -handle $handle -saliencyMap $saliencyMap]
```

See the test script `tests/test_opencv_saliency.tcl` for more usage patterns and error handling examples. 