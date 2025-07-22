# OpenCV Tcl Binding Refactor Plan: Namespace & Naming Violations

## Overview
This document lists all Tcl commands in the OpenCV Tcl binding that violate(d) the project’s namespace and naming conventions. It also provides a plan for refactoring them to comply with the following rules:

- **All commands must be registered under their own sub-namespace** (e.g., `::opencv::ximgproc::superpixelLscIterate`).
- **All commands must use camelCase** (e.g., `superpixelLscIterate`).
- **No snake_case or mixed-case names** should be present.
- **No commands should be directly under `::opencv`**; each should be in its own module namespace.

---

## Violating Commands (as of original codebase)

### ximgproc, features2d, ml, calib3d modules
- **Status:** ✅ All Tcl command registrations for these modules have been refactored to use the correct sub-namespace and camelCase naming as of [commit 2f2715e].
- **Usages in examples and tests:** No usages of the old command names were found, so no changes were needed in those files.

### (Original table of violations retained for historical reference)

<details>
<summary>Show original violations table</summary>

#### ximgproc module (src/ximgproc.cpp)
| Current Command                        | Problem         | Should Be                                 |
|----------------------------------------|-----------------|-------------------------------------------|
| opencv::superpixelLSCIterate           | No sub-namespace| opencv::ximgproc::superpixelLscIterate    |
| opencv::superpixelSLICIterate          | No sub-namespace| opencv::ximgproc::superpixelSlicIterate   |
| opencv::superpixelSEEDSIterate         | No sub-namespace| opencv::ximgproc::superpixelSeedsIterate  |
| opencv::superpixelSLICGetNumberOfSuperpixels | No sub-namespace| opencv::ximgproc::superpixelSlicGetNumberOfSuperpixels |
| opencv::superpixelSLICGetLabels        | No sub-namespace| opencv::ximgproc::superpixelSlicGetLabels |
| opencv::superpixelSLICGetLabelContourMask | No sub-namespace| opencv::ximgproc::superpixelSlicGetLabelContourMask |
| opencv::superpixelSLICEnforceLabelConnectivity | No sub-namespace| opencv::ximgproc::superpixelSlicEnforceLabelConnectivity |
| opencv::superpixelLSCGetLabels         | No sub-namespace| opencv::ximgproc::superpixelLscGetLabels  |
| opencv::superpixelLSCGetLabelContourMask | No sub-namespace| opencv::ximgproc::superpixelLscGetLabelContourMask |
| opencv::superpixelLSCGetNumberOfSuperpixels | No sub-namespace| opencv::ximgproc::superpixelLscGetNumberOfSuperpixels |
| opencv::superpixelLSCEnforceLabelConnectivity | No sub-namespace| opencv::ximgproc::superpixelLscEnforceLabelConnectivity |
| opencv::superpixelSEEDSGetLabels       | No sub-namespace| opencv::ximgproc::superpixelSeedsGetLabels|
| opencv::superpixelSEEDSGetLabelContourMask | No sub-namespace| opencv::ximgproc::superpixelSeedsGetLabelContourMask |
| opencv::superpixelSEEDSGetNumberOfSuperpixels | No sub-namespace| opencv::ximgproc::superpixelSeedsGetNumberOfSuperpixels |
| opencv::structuredEdgeDetectionDetectEdges | No sub-namespace| opencv::ximgproc::structuredEdgeDetectionDetectEdges |
| opencv::structuredEdgeDetectionComputeOrientation | No sub-namespace| opencv::ximgproc::structuredEdgeDetectionComputeOrientation |
| opencv::structuredEdgeDetectionEdgesNms | No sub-namespace| opencv::ximgproc::structuredEdgeDetectionEdgesNms |
| opencv::structuredEdgeDetectionRelease  | No sub-namespace| opencv::ximgproc::structuredEdgeDetectionRelease |
| opencv::createSuperpixelSLIC           | No sub-namespace| opencv::ximgproc::createSuperpixelSlic    |
| opencv::createSuperpixelLSC            | No sub-namespace| opencv::ximgproc::createSuperpixelLsc     |
| opencv::createSuperpixelSEEDS          | No sub-namespace| opencv::ximgproc::createSuperpixelSeeds   |
| opencv::createFastLineDetector         | No sub-namespace| opencv::ximgproc::createFastLineDetector  |
| opencv::fastLineDetectorDetect         | No sub-namespace| opencv::ximgproc::fastLineDetectorDetect  |
| opencv::fastLineDetectorDrawSegments   | No sub-namespace| opencv::ximgproc::fastLineDetectorDrawSegments |
| opencv::fastLineDetectorRelease        | No sub-namespace| opencv::ximgproc::fastLineDetectorRelease |
| opencv::ridgeFilter                    | No sub-namespace| opencv::ximgproc::ridgeFilter             |
| opencv::fourierDescriptors             | No sub-namespace| opencv::ximgproc::fourierDescriptors      |
| opencv::createEdgeBoxes                | No sub-namespace| opencv::ximgproc::createEdgeBoxes         |
| opencv::edgeBoxesGetBoundingBoxes      | No sub-namespace| opencv::ximgproc::edgeBoxesGetBoundingBoxes |
| opencv::edgeBoxesSetParams             | No sub-namespace| opencv::ximgproc::edgeBoxesSetParams      |
| opencv::edgeBoxesRelease               | No sub-namespace| opencv::ximgproc::edgeBoxesRelease        |
| opencv::createStructuredEdgeDetection  | No sub-namespace| opencv::ximgproc::createStructuredEdgeDetection |
| opencv::niBlackThreshold               | No sub-namespace| opencv::ximgproc::niBlackThreshold        |
| opencv::thinning                       | No sub-namespace| opencv::ximgproc::thinning                |
| opencv::anisotropicDiffusion           | No sub-namespace| opencv::ximgproc::anisotropicDiffusion    |
| opencv::dtFilter                       | No sub-namespace| opencv::ximgproc::dtFilter                |
| opencv::guidedFilter                   | No sub-namespace| opencv::ximgproc::guidedFilter            |
| opencv::amFilter                       | No sub-namespace| opencv::ximgproc::amFilter                |
| opencv::jointBilateralFilter           | No sub-namespace| opencv::ximgproc::jointBilateralFilter    |
| opencv::bilateralTextureFilter         | No sub-namespace| opencv::ximgproc::bilateralTextureFilter  |
| opencv::rollingGuidanceFilter          | No sub-namespace| opencv::ximgproc::rollingGuidanceFilter   |
| opencv::fastBilateralSolverFilter      | No sub-namespace| opencv::ximgproc::fastBilateralSolverFilter |
| opencv::fastGlobalSmootherFilter       | No sub-namespace| opencv::ximgproc::fastGlobalSmootherFilter |
| opencv::l0Smooth                       | No sub-namespace| opencv::ximgproc::l0Smooth                |
| opencv::weightedMedianFilter           | No sub-namespace| opencv::ximgproc::weightedMedianFilter    |
| opencv::ximgprocVersion                | No sub-namespace| opencv::ximgproc::version                 |

#### feature_detection module (src/feature_detection.cpp)
| Current Command         | Problem         | Should Be                                 |
|------------------------|-----------------|-------------------------------------------|
| opencv::corner_harris  | snake_case      | opencv::features2d::cornerHarris           |
| opencv::SIFT_create    | mixed-case      | opencv::features2d::siftCreate             |
| opencv::ORB_create     | mixed-case      | opencv::features2d::orbCreate              |
| opencv::BRISK_create   | mixed-case      | opencv::features2d::briskCreate            |
| opencv::AKAZE_create   | mixed-case      | opencv::features2d::akazeCreate            |
| opencv::FAST_create    | mixed-case      | opencv::features2d::fastCreate             |
| opencv::detectKeypoints| No sub-namespace| opencv::features2d::detectKeypoints        |
| opencv::computeDescriptors| No sub-namespace| opencv::features2d::computeDescriptors   |
| opencv::detectAndCompute| No sub-namespace| opencv::features2d::detectAndCompute      |
| opencv::BFMatcher_create| mixed-case      | opencv::features2d::bfMatcherCreate        |
| opencv::BFMatcher_match| mixed-case      | opencv::features2d::bfMatcherMatch         |
| opencv::BFMatcher_knnMatch| mixed-case   | opencv::features2d::bfMatcherKnnMatch      |

#### ml module (src/ml.cpp)
| Current Command         | Problem         | Should Be                                 |
|------------------------|-----------------|-------------------------------------------|
| opencv::mlSVMSetType   | No sub-namespace| opencv::ml::svmSetType                     |
| opencv::mlSVMSetKernel | No sub-namespace| opencv::ml::svmSetKernel                   |
| opencv::mlSVMSetC      | No sub-namespace| opencv::ml::svmSetC                        |
| opencv::mlSVMSetGamma  | No sub-namespace| opencv::ml::svmSetGamma                    |
| opencv::mlSVMSave      | No sub-namespace| opencv::ml::svmSave                        |
| opencv::mlSVMLoad      | No sub-namespace| opencv::ml::svmLoad                        |
| opencv::mlSVMTrainAuto | No sub-namespace| opencv::ml::svmTrainAuto                   |
| opencv::mlSVMPredict   | No sub-namespace| opencv::ml::svmPredict                     |
| opencv::mlKNearestTrain| No sub-namespace| opencv::ml::kNearestTrain                  |
| opencv::mlKNearestPredict| No sub-namespace| opencv::ml::kNearestPredict              |
| opencv::mlKNearestCreate| No sub-namespace| opencv::ml::kNearestCreate                |
| opencv::mlRTreesCreate | No sub-namespace| opencv::ml::rTreesCreate                   |
| opencv::mlRTreesTrain  | No sub-namespace| opencv::ml::rTreesTrain                    |
| opencv::mlRTreesPredict| No sub-namespace| opencv::ml::rTreesPredict                  |
| opencv::mlANNMLPCreate | No sub-namespace| opencv::ml::annMLPCreate                   |
| opencv::mlANNMLPTrain  | No sub-namespace| opencv::ml::annMLPTrain                    |
| opencv::mlANNMLPPredict| No sub-namespace| opencv::ml::annMLPPredict                  |

#### calib3d module (src/calib3d.cpp)
| Current Command         | Problem         | Should Be                                 |
|------------------------|-----------------|-------------------------------------------|
| opencv::projectPoints  | No sub-namespace| opencv::calib3d::projectPoints             |
| opencv::triangulatePoints| No sub-namespace| opencv::calib3d::triangulatePoints       |
| opencv::solvePnP       | No sub-namespace| opencv::calib3d::solvePnP                  |
| opencv::findHomography | No sub-namespace| opencv::calib3d::findHomography            |
| opencv::findFundamentalMat| No sub-namespace| opencv::calib3d::findFundamentalMat     |
| opencv::stereoCalibrate| No sub-namespace| opencv::calib3d::stereoCalibrate           |
| opencv::stereoRectify  | No sub-namespace| opencv::calib3d::stereoRectify             |
| opencv::reprojectImageTo3D| No sub-namespace| opencv::calib3d::reprojectImageTo3D     |
| opencv::calibrateCamera| No sub-namespace| opencv::calib3d::calibrateCamera           |
| opencv::undistortPoints| No sub-namespace| opencv::calib3d::undistortPoints           |
| opencv::initUndistortRectifyMap| No sub-namespace| opencv::calib3d::initUndistortRectifyMap|

</details>

---

## Refactor Plan

1. **Update all registration functions** to use the correct sub-namespace and camelCase names for every command. **(Completed for ximgproc, features2d, ml, calib3d)**
2. **Rename all snake_case and mixed-case commands** to camelCase. **(Completed for ximgproc, features2d, ml, calib3d)**
3. **Update all documentation, examples, and tests** to use the new command names and namespaces. **(Checked: no changes needed for ximgproc, features2d, ml, calib3d)**
4. **Deprecate old command names** (optionally, provide aliases for backward compatibility, but this is not required by current project rules).
5. **Enforce these conventions for all new commands** going forward.

---

**This file should be updated as refactoring progresses.** 