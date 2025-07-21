#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/photo.hpp>

// opencv::fastNlMeansDenoising src h
TCL_CMD_IMPL(OpencvFastNlMeansDenoising) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "src h");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty() || src.channels() != 1) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid source matrix (must be single-channel)"), TCL_STATIC);
        return TCL_ERROR;
    }
    double h;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &h) != TCL_OK) {
        return TCL_ERROR;
    }
    cv::Mat dst;
    cv::fastNlMeansDenoising(src, dst, h);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// Registration function for photo commands
void RegisterPhotoCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::fastNlMeansDenoising", OpencvFastNlMeansDenoising, nullptr, nullptr);
} 