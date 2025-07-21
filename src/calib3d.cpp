#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>

// opencv::findChessboardCorners image patternSizeList
TCL_CMD_IMPL(OpencvFindChessboardCorners) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "image patternSizeList");
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (image.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    // patternSizeList: {cols rows}
    cv::Size patternSize = OpenCVUtils::GetSizeFromList(interp, objv[2]);
    if (patternSize.width <= 0 || patternSize.height <= 0) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid pattern size"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point2f> corners;
    bool found = cv::findChessboardCorners(image, patternSize, corners);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : corners) {
        Tcl_ListObjAppendElement(interp, resultList, OpenCVUtils::CreatePointList(interp, pt));
    }
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewBooleanObj(found));
    Tcl_ListObjAppendElement(interp, result, resultList);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// Registration function for calib3d commands
void RegisterCalib3dCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::findChessboardCorners", OpencvFindChessboardCorners_Cmd, nullptr, nullptr);
} 