#include "opencv_tcl.h"
#include <tcl.h>

// good_features_to_track command implementation
TCL_CMD_IMPL(OpencvGoodFeaturesToTrack) {
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "img ?maxCorners? ?qualityLevel?");
        return TCL_ERROR;
    }
    
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (img.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    int maxCorners = 25;
    if (objc >= 3) {
        if (Tcl_GetIntFromObj(interp, objv[2], &maxCorners) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    double qualityLevel = 0.01;
    if (objc == 4) {
        if (Tcl_GetDoubleFromObj(interp, objv[3], &qualityLevel) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    std::vector<cv::Point2f> corners;
    cv::goodFeaturesToTrack(img, corners, maxCorners, qualityLevel, 10.0);
    
    // Convert corners to TCL list
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& corner : corners) {
        Tcl_ListObjAppendElement(interp, resultList, OpenCVUtils::CreatePointList(interp, corner));
    }
    
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}

// corner_harris command implementation
TCL_CMD_IMPL(OpencvCornerHarris) {
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "img ?blockSize? ?ksize?");
        return TCL_ERROR;
    }
    
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (img.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    int blockSize = 2;
    if (objc >= 3) {
        if (Tcl_GetIntFromObj(interp, objv[2], &blockSize) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    int ksize = 3;
    if (objc == 4) {
        if (Tcl_GetIntFromObj(interp, objv[3], &ksize) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    cv::Mat dst;
    cv::cornerHarris(img, dst, blockSize, ksize, 0.04);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
} 

// Registration function for feature detection commands
void RegisterFeatureDetectionCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::good_features_to_track", OpencvGoodFeaturesToTrack_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::corner_harris", OpencvCornerHarris_Cmd, nullptr, nullptr);
} 