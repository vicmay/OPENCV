# OpenCV Tcl CALIB3D Module

This document describes the Tcl commands available in the `::opencv::calib3d` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| calibrateCamera | Camera calibration | objectPoints imagePoints imageSize | Returns [cameraMatrix, distCoeffs, error] |
| solvePnP | Pose estimation | objectPoints imagePoints cameraMatrix distCoeffs | Returns [rvec, tvec, ok] |
| findFundamentalMat | Find fundamental matrix | points1 points2 | Returns mat |
| findHomography | Find homography | srcPoints dstPoints | Returns mat |
| projectPoints | Project 3D points | objectPoints rvec tvec cameraMatrix distCoeffs | Returns list of 2D points |
| triangulatePoints | Triangulate points | projMat1 projMat2 points1 points2 | Returns mat |
| stereoCalibrate | Stereo calibration | objectPoints imagePoints1 imagePoints2 imageSize | Returns [cameraMatrix1, distCoeffs1, cameraMatrix2, distCoeffs2, R, T, E, F, error] |
| stereoRectify | Stereo rectification | cameraMatrix1 distCoeffs1 cameraMatrix2 distCoeffs2 imageSize R T | Returns [R1, R2, P1, P2, Q] |
| undistortPoints | Undistort points | src cameraMatrix distCoeffs | Returns list of 2D points |
| initUndistortRectifyMap | Init undistort/rectify map | cameraMatrix distCoeffs R P size | Returns [map1, map2] |
| reprojectImageTo3D | Reproject disparity to 3D | disparity Q | Returns mat |

## Usage Examples

```tcl
# Calibrate camera
set result [::opencv::calib3d::calibrateCamera $objectPoints $imagePoints {640 480}]
set cameraMatrix [lindex $result 0]
set distCoeffs [lindex $result 1]
set error [lindex $result 2]

# Solve PnP
set pose [::opencv::calib3d::solvePnP $objectPoints $imagePoints $cameraMatrix $distCoeffs]
set rvec [lindex $pose 0]
set tvec [lindex $pose 1]
set ok [lindex $pose 2]

# Stereo rectification
set rect [::opencv::calib3d::stereoRectify $cameraMatrix1 $distCoeffs1 $cameraMatrix2 $distCoeffs2 {640 480} $R $T]
set R1 [lindex $rect 0]
set R2 [lindex $rect 1]
set P1 [lindex $rect 2]
set P2 [lindex $rect 3]
set Q [lindex $rect 4]
``` 