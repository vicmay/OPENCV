#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/stitching.hpp>
#include <vector>
#include <unordered_map>

// Handle management for Stitcher objects
static std::unordered_map<std::string, cv::Ptr<cv::Stitcher>> stitcher_handles;
static int stitcher_counter = 0;

// Helper: parse named arguments (add if not present)
static int parse_named_args(Tcl_Interp* interp, int objc, Tcl_Obj *const objv[], std::map<std::string, Tcl_Obj*>& args, int start=1) {
    for (int i = start; i < objc; i += 2) {
        if (i+1 >= objc) {
            Tcl_SetResult(interp, (char*)"Missing value for argument", TCL_STATIC);
            return TCL_ERROR;
        }
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i+1];
    }
    return TCL_OK;
}

// opencv::stitchImages imageList
TCL_CMD_IMPL(OpencvStitchImages) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    if (args.find("-images") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -images argument"), TCL_STATIC);
        return TCL_ERROR;
    }

    int listLen;
    Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, args["-images"], &listLen, &listElems) != TCL_OK || listLen < 2) {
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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    int mode = cv::Stitcher::PANORAMA;
    if (args.find("-mode") != args.end()) {
        if (Tcl_GetIntFromObj(interp, args["-mode"], &mode) != TCL_OK) return TCL_ERROR;
    }
    std::string handle = "stitcher_" + std::to_string(++stitcher_counter);
    stitcher_handles[handle] = cv::Stitcher::create((cv::Stitcher::Mode)mode);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::stitcher_destroy handle
TCL_CMD_IMPL(OpencvStitcherDestroy) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    if (args.find("-handle") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -handle argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    stitcher_handles.erase(handle);
    return TCL_OK;
}

// opencv::stitcher_setMode handle mode
TCL_CMD_IMPL(OpencvStitcherSetMode) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    if (args.find("-handle") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -handle argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    if (args.find("-mode") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -mode argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    int mode;
    if (Tcl_GetIntFromObj(interp, args["-mode"], &mode) != TCL_OK) return TCL_ERROR;
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    it->second->setPanoConfidenceThresh((cv::Stitcher::Mode)mode);
    return TCL_OK;
}

// opencv::stitcher_estimateTransform handle imageList
TCL_CMD_IMPL(OpencvStitcherEstimateTransform) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    if (args.find("-handle") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -handle argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    if (args.find("-images") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -images argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, args["-images"], &listLen, &listElems) != TCL_OK || listLen < 2) return TCL_ERROR;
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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    if (args.find("-handle") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -handle argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    std::vector<cv::Mat> images;
    if (args.find("-images") != args.end()) {
        int listLen; Tcl_Obj** listElems;
        if (Tcl_ListObjGetElements(interp, args["-images"], &listLen, &listElems) != TCL_OK || listLen < 2) return TCL_ERROR;
        for (int i = 0; i < listLen; ++i) {
            cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
            if (img.empty()) return TCL_ERROR;
            images.push_back(img);
        }
    }
    cv::Mat pano;
    cv::Stitcher::Status status = (args.find("-images") != args.end()) ? it->second->composePanorama(images, pano) : it->second->composePanorama(pano);
    if (status != cv::Stitcher::OK) return TCL_ERROR;
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, pano));
    return TCL_OK;
}

// opencv::stitcher_status handle
TCL_CMD_IMPL(OpencvStitcherStatus) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    if (args.find("-handle") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -handle argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = stitcher_handles.find(handle);
    if (it == stitcher_handles.end()) return TCL_ERROR;
    // No direct status, so just return 1 if exists
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}

// Registration function for stitching commands
void RegisterStitchingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::stitching::stitchImages", OpencvStitchImages_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitching::stitcher_create", OpencvStitcherCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitching::stitcher_destroy", OpencvStitcherDestroy_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitching::stitcher_setMode", OpencvStitcherSetMode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitching::stitcher_estimateTransform", OpencvStitcherEstimateTransform_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitching::stitcher_composePanorama", OpencvStitcherComposePanorama_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stitching::stitcher_status", OpencvStitcherStatus_Cmd, nullptr, nullptr);
} 