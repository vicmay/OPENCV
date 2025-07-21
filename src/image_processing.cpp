#include "opencv_tcl.h"
#include <tcl.h>

// gaussian_blur command implementation
TCL_CMD_IMPL(OpencvGaussianBlur) {
    if (objc < 4 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src ksize_x ksize_y ?sigma_x?");
        return TCL_ERROR;
    }
    
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid source matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    int ksizeX, ksizeY;
    if (Tcl_GetIntFromObj(interp, objv[2], &ksizeX) != TCL_OK) {
        return TCL_ERROR;
    }
    if (Tcl_GetIntFromObj(interp, objv[3], &ksizeY) != TCL_OK) {
        return TCL_ERROR;
    }
    
    double sigmaX = 0.0;
    if (objc == 5) {
        if (Tcl_GetDoubleFromObj(interp, objv[4], &sigmaX) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    cv::Mat dst;
    cv::GaussianBlur(src, dst, cv::Size(ksizeX, ksizeY), sigmaX);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// cvt_color command implementation
TCL_CMD_IMPL(OpencvCvtColor) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "src code");
        return TCL_ERROR;
    }
    
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid source matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    int code;
    if (Tcl_GetIntFromObj(interp, objv[2], &code) != TCL_OK) {
        return TCL_ERROR;
    }
    
    cv::Mat dst;
    cv::cvtColor(src, dst, code);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// threshold command implementation
TCL_CMD_IMPL(OpencvThreshold) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src thresh maxval");
        return TCL_ERROR;
    }
    
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid source matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    double thresh, maxval;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &thresh) != TCL_OK) {
        return TCL_ERROR;
    }
    if (Tcl_GetDoubleFromObj(interp, objv[3], &maxval) != TCL_OK) {
        return TCL_ERROR;
    }
    
    cv::Mat dst;
    double retval = cv::threshold(src, dst, thresh, maxval, cv::THRESH_BINARY);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// canny command implementation
TCL_CMD_IMPL(OpencvCanny) {
    if (objc < 3 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src threshold1 ?threshold2?");
        return TCL_ERROR;
    }
    
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid source matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    double threshold1, threshold2;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &threshold1) != TCL_OK) {
        return TCL_ERROR;
    }
    
    if (objc == 4) {
        if (Tcl_GetDoubleFromObj(interp, objv[3], &threshold2) != TCL_OK) {
            return TCL_ERROR;
        }
    } else {
        threshold2 = threshold1 * 2.0;
    }
    
    cv::Mat dst;
    cv::Canny(src, dst, threshold1, threshold2);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// resize command implementation
TCL_CMD_IMPL(OpencvResize) {
    if (objc < 3 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src size ?interpolation?");
        return TCL_ERROR;
    }
    
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid source matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    cv::Size size = OpenCVUtils::GetSizeFromList(interp, objv[2]);
    if (size.width <= 0 || size.height <= 0) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid size"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    int interpolation = cv::INTER_LINEAR;
    if (objc == 4) {
        if (Tcl_GetIntFromObj(interp, objv[3], &interpolation) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    cv::Mat dst;
    cv::resize(src, dst, size, 0, 0, interpolation);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// flip command implementation
TCL_CMD_IMPL(OpencvFlip) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "src flipCode");
        return TCL_ERROR;
    }
    
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid source matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    int flipCode;
    if (Tcl_GetIntFromObj(interp, objv[2], &flipCode) != TCL_OK) {
        return TCL_ERROR;
    }
    
    cv::Mat dst;
    cv::flip(src, dst, flipCode);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
} 