#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/stitching.hpp>
#include <vector>

// opencv::stitchImages imageList
TCL_CMD_IMPL(OpencvStitchImages) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "imageList");
        return TCL_ERROR;
    }
    int listLen;
    Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 2) {
        Tcl_SetResult(interp, const_cast<char*>("imageList must have at least 2 images"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, const_cast<char*>("Invalid image in list"), TCL_STATIC);
            return TCL_ERROR;
        }
        images.push_back(img);
    }
    cv::Mat pano;
    cv::Stitcher::Mode mode = cv::Stitcher::PANORAMA;
    cv::Ptr<cv::Stitcher> stitcher = cv::Stitcher::create(mode);
    cv::Stitcher::Status status = stitcher->stitch(images, pano);
    if (status != cv::Stitcher::OK) {
        Tcl_SetResult(interp, const_cast<char*>("Stitching failed"), TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, pano));
    return TCL_OK;
}

// Registration function for stitching commands
void RegisterStitchingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::stitchImages", OpencvStitchImages_Cmd, nullptr, nullptr);
} 