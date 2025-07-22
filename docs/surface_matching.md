# OpenCV Tcl Surface Matching Module

This document describes the Tcl commands available in the `::opencv::surfaceMatching` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createPPF3DDetector | Create a PPF3DDetector handle | ?-samplingStep <float>? ?-distanceStep <float>? ?-numAngles <int>? | Returns handle |
| ppf3dTrainModel | Train PPF3DDetector model | -handle <handle> -model <mat> | |
| ppf3dMatch | Match scene with PPF3DDetector | -handle <handle> -scene <mat> ?-relativeSceneSampleStep <float>? ?-relativeSceneDistance <float>? | Returns list of pose handles |
| ppf3dSetSearchParams | Set search params for PPF3DDetector | -handle <handle> ?-positionThreshold <float>? ?-rotationThreshold <float>? ?-useWeightedClustering <bool>? | |
| createICP | Create ICP handle | ?-iterations <int>? ?-tolerance <float>? ?-rejectionScale <float>? ?-numLevels <int>? ?-sampleType <int>? ?-numMaxCorr <int>? | Returns handle |
| icpRegisterModelToScene | Register model to scene with ICP | -handle <handle> -model <mat> -scene <mat> | Returns {residual poseMat ret} |
| icpRegisterModelToScenePoses | Register model to scene with ICP and poses | -handle <handle> -model <mat> -scene <mat> -poses <list> | Returns list of pose handles |
| loadPLYSimple | Load PLY file as matrix | -filename <string> ?-withNormals <bool>? | Returns matrix |
| writePLY | Write matrix to PLY file | -pc <mat> -filename <string> | |
| poseGetPoseMatrix | Get pose matrix from pose handle | -handle <handle> | Returns 4x4 matrix |
| poseGetTranslation | Get translation from pose handle | -handle <handle> | Returns list of 3 floats |
| poseGetQuaternion | Get quaternion from pose handle | -handle <handle> | Returns list of 4 floats |

## Usage Examples

```tcl
# Create a PPF3DDetector handle
set ppf [::opencv::surfaceMatching::createPPF3DDetector]

# Train model
::opencv::surfaceMatching::ppf3dTrainModel -handle $ppf -model $modelMat

# Match scene
set poses [::opencv::surfaceMatching::ppf3dMatch -handle $ppf -scene $sceneMat]

# Get pose matrix
set poseMat [::opencv::surfaceMatching::poseGetPoseMatrix -handle [lindex $poses 0]]
```

See the test script `tests/test_opencv_surface_matching.tcl` for more usage patterns and error handling examples. 