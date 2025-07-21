#include "opencv_tcl.h"
#include <tcl.h>

// line command implementation
TCL_CMD_IMPL(OpencvLine) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "img pt1 pt2 color");
        return TCL_ERROR;
    }
    
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (img.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    cv::Point pt1 = OpenCVUtils::GetPointFromList(interp, objv[2]);
    cv::Point pt2 = OpenCVUtils::GetPointFromList(interp, objv[3]);
    cv::Scalar color = OpenCVUtils::GetScalarFromList(interp, objv[4]);
    
    cv::line(img, pt1, pt2, color);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, img));
    return TCL_OK;
}

// rectangle command implementation
TCL_CMD_IMPL(OpencvRectangle) {
    if (objc < 4 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "img pt1 pt2 ?color?");
        return TCL_ERROR;
    }
    
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (img.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    cv::Point pt1 = OpenCVUtils::GetPointFromList(interp, objv[2]);
    cv::Point pt2 = OpenCVUtils::GetPointFromList(interp, objv[3]);
    
    cv::Scalar color(255, 255, 255); // Default white
    if (objc == 5) {
        color = OpenCVUtils::GetScalarFromList(interp, objv[4]);
    }
    
    cv::rectangle(img, pt1, pt2, color);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, img));
    return TCL_OK;
}

// circle command implementation
TCL_CMD_IMPL(OpencvCircle) {
    if (objc < 4 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "img center radius ?color?");
        return TCL_ERROR;
    }
    
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (img.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    cv::Point center = OpenCVUtils::GetPointFromList(interp, objv[2]);
    
    int radius;
    if (Tcl_GetIntFromObj(interp, objv[3], &radius) != TCL_OK) {
        return TCL_ERROR;
    }
    
    cv::Scalar color(255, 255, 255); // Default white
    if (objc == 5) {
        color = OpenCVUtils::GetScalarFromList(interp, objv[4]);
    }
    
    cv::circle(img, center, radius, color);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, img));
    return TCL_OK;
}

// put_text command implementation
TCL_CMD_IMPL(OpencvPutText) {
    if (objc < 4 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "img text org ?color?");
        return TCL_ERROR;
    }
    
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (img.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    const char* text = Tcl_GetString(objv[2]);
    cv::Point org = OpenCVUtils::GetPointFromList(interp, objv[3]);
    
    cv::Scalar color(255, 255, 255); // Default white
    if (objc == 5) {
        color = OpenCVUtils::GetScalarFromList(interp, objv[4]);
    }
    
    cv::putText(img, text, org, cv::FONT_HERSHEY_SIMPLEX, 1.0, color);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, img));
    return TCL_OK;
} 