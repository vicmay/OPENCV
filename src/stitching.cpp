#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/stitching.hpp>
#include <vector>
#include <unordered_map>

// Handle management for Stitcher objects
static std::unordered_map<std::string, cv::Ptr<cv::Stitcher>> stitcher_handles;
static int stitcher_counter = 0;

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

// opencv::stitcher_create ?mode?
TCL_CMD_IMPL(OpencvStitcherCreate) {
    int mode = cv::Stitcher::PANORAMA;
    if (objc == 2) {
        if (Tcl_GetIntFromObj(interp, objv[1], &mode) != TCL_OK) return TCL_ERROR;
    }
    std::string handle = "stitcher_" + std::to_string(++stitcher_counter);
    stitcher_handles[handle] = cv::Stitcher::create((cv::Stitcher::Mode)mode);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::stitcher_destroy handle
TCL_CMD_IMPL(OpencvStitcherDestroy) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    stitcher_handles.erase(handle);
    return TCL_OK;
}

// opencv::stitcher_setMode handle mode
TCL_CMD_IMPL(OpencvStitcherSetMode) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "handle mode");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    int mode;
    if (Tcl_GetIntFromObj(interp, objv[2], &mode) != TCL_OK) return TCL_ERROR;
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    it->second->setPanoConfidenceThresh((cv::Stitcher::Mode)mode);
    return TCL_OK;
}

// opencv::stitcher_estimateTransform handle imageList
TCL_CMD_IMPL(OpencvStitcherEstimateTransform) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "handle imageList");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[2], &listLen, &listElems) != TCL_OK || listLen < 2) return TCL_ERROR;
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) return TCL_ERROR;
        images.push_back(img);
    }
    cv::Stitcher::Status status = it->second->estimateTransform(images);
    Tcl_SetObjResult(interp, Tcl_NewIntObj((int)status));
    return TCL_OK;
}

// opencv::stitcher_composePanorama handle ?imageList?
TCL_CMD_IMPL(OpencvStitcherComposePanorama) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "handle ?imageList?");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    std::vector<cv::Mat> images;
    if (objc == 3) {
        int listLen; Tcl_Obj** listElems;
        if (Tcl_ListObjGetElements(interp, objv[2], &listLen, &listElems) != TCL_OK || listLen < 2) return TCL_ERROR;
        for (int i = 0; i < listLen; ++i) {
            cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
            if (img.empty()) return TCL_ERROR;
            images.push_back(img);
        }
    }
    cv::Mat pano;
    cv::Stitcher::Status status = (objc == 3) ? it->second->composePanorama(images, pano) : it->second->composePanorama(pano);
    if (status != cv::Stitcher::OK) return TCL_ERROR;
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, pano));
    return TCL_OK;
}

// opencv::stitcher_status handle
TCL_CMD_IMPL(OpencvStitcherStatus) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    // No direct status, so just return 1 if exists
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}

// Registration function for stitching commands
void RegisterStitchingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::stitchImages", OpencvStitchImages_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitcher_create", OpencvStitcherCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitcher_destroy", OpencvStitcherDestroy_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitcher_setMode", OpencvStitcherSetMode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitcher_estimateTransform", OpencvStitcherEstimateTransform_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitcher_composePanorama", OpencvStitcherComposePanorama_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitcher_status", OpencvStitcherStatus_Cmd, nullptr, nullptr);
} 