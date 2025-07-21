#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>

// opencv::detectMultiScale image cascadePath
TCL_CMD_IMPL(OpencvDetectMultiScale) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "image cascadePath");
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (image.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* cascadePath = Tcl_GetString(objv[2]);
    cv::CascadeClassifier cascade;
    if (!cascade.load(cascadePath)) {
        Tcl_SetResult(interp, const_cast<char*>("Failed to load cascade"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Rect> objects;
    cascade.detectMultiScale(image, objects);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& rect : objects) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.height));
        Tcl_ListObjAppendElement(interp, resultList, rectList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}

// Registration function for objdetect commands
void RegisterObjdetectCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::detectMultiScale", OpencvDetectMultiScale_Cmd, nullptr, nullptr);
} 