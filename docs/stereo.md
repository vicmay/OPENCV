# OpenCV Tcl STEREO Module

This document describes the Tcl commands available in the `::opencv::stereo` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| info | Module info (stub) | none | Returns error (skeleton) |
| createStereoBM | Create StereoBM handle | ?-numDisparities <int>? ?-blockSize <int>? | Returns handle |
| createStereoSGBM | Create StereoSGBM handle | ?-minDisparity <int>? ?-numDisparities <int>? ?-blockSize <int>? ?-P1 <int>? ?-P2 <int>? ?-disp12MaxDiff <int>? ?-preFilterCap <int>? ?-uniquenessRatio <int>? ?-speckleWindowSize <int>? ?-speckleRange <int>? ?-mode <int>? | Returns handle |
| stereoBMCompute | Compute disparity (BM) | -handle <handle> -left <mat> -right <mat> | Returns mat |
| stereoSGBMCompute | Compute disparity (SGBM) | -handle <handle> -left <mat> -right <mat> | Returns mat |
| stereoBMGetBlockSize / stereoBMSetBlockSize | Get/set block size (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetDisp12MaxDiff / stereoBMSetDisp12MaxDiff | Get/set disp12MaxDiff (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetMinDisparity / stereoBMSetMinDisparity | Get/set min disparity (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetNumDisparities / stereoBMSetNumDisparities | Get/set num disparities (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetSpeckleRange / stereoBMSetSpeckleRange | Get/set speckle range (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetSpeckleWindowSize / stereoBMSetSpeckleWindowSize | Get/set speckle window size (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetUniquenessRatio / stereoBMSetUniquenessRatio | Get/set uniqueness ratio (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetPreFilterCap / stereoBMSetPreFilterCap | Get/set pre-filter cap (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetPreFilterSize / stereoBMSetPreFilterSize | Get/set pre-filter size (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetPreFilterType / stereoBMSetPreFilterType | Get/set pre-filter type (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetSmallerBlockSize / stereoBMSetSmallerBlockSize | Get/set smaller block size (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetTextureThreshold / stereoBMSetTextureThreshold | Get/set texture threshold (BM) | -handle <handle> ?-value <int>? | |
| stereoBMGetROI1 / stereoBMSetROI1 | Get/set ROI1 (BM) | -handle <handle> ?-value <list: x y w h>? | |
| stereoBMGetROI2 / stereoBMSetROI2 | Get/set ROI2 (BM) | -handle <handle> ?-value <list: x y w h>? | |
| stereoSGBMGetBlockSize / stereoSGBMSetBlockSize | Get/set block size (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetDisp12MaxDiff / stereoSGBMSetDisp12MaxDiff | Get/set disp12MaxDiff (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetMinDisparity / stereoSGBMSetMinDisparity | Get/set min disparity (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetNumDisparities / stereoSGBMSetNumDisparities | Get/set num disparities (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetSpeckleRange / stereoSGBMSetSpeckleRange | Get/set speckle range (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetSpeckleWindowSize / stereoSGBMSetSpeckleWindowSize | Get/set speckle window size (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetUniquenessRatio / stereoSGBMSetUniquenessRatio | Get/set uniqueness ratio (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetPreFilterCap / stereoSGBMSetPreFilterCap | Get/set pre-filter cap (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetP1 / stereoSGBMSetP1 | Get/set P1 (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetP2 / stereoSGBMSetP2 | Get/set P2 (SGBM) | -handle <handle> ?-value <int>? | |
| stereoSGBMGetMode / stereoSGBMSetMode | Get/set mode (SGBM) | -handle <handle> ?-value <int>? | |

## Usage Examples

```tcl
# Create StereoBM and compute disparity
set bm [::opencv::stereo::createStereoBM]
set disp [::opencv::stereo::stereoBMCompute -handle $bm -left $left -right $right]

# Get/set block size
set blockSize [::opencv::stereo::stereoBMGetBlockSize -handle $bm]
::opencv::stereo::stereoBMSetBlockSize -handle $bm -value 21

# Create StereoSGBM and compute disparity
set sgbm [::opencv::stereo::createStereoSGBM]
set disp2 [::opencv::stereo::stereoSGBMCompute -handle $sgbm -left $left -right $right]
``` 