#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/stereo.hpp>
#include <opencv2/calib3d.hpp>
#include <string>
#include <unordered_map>

using namespace cv;

// Handle management for stereo matchers
static std::unordered_map<std::string, Ptr<StereoBM>> stereobm_handles;
static int stereobm_counter = 0;
static std::unordered_map<std::string, Ptr<StereoSGBM>> stereosgbm_handles;
static int stereosgbm_counter = 0;

// TCL: opencv::stereo::createStereoBM ?-numDisparities int? ?-blockSize int?
TCL_CMD_IMPL(OpencvStereoCreateStereoBM) {
    int numDisparities = 16;
    int blockSize = 15;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        if (key == "-numDisparities") Tcl_GetIntFromObj(interp, objv[i + 1], &numDisparities);
        if (key == "-blockSize") Tcl_GetIntFromObj(interp, objv[i + 1], &blockSize);
    }
    std::string handle = "stereobm_" + std::to_string(++stereobm_counter);
    stereobm_handles[handle] = StereoBM::create(numDisparities, blockSize);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::stereo::createStereoSGBM ?-minDisparity int? ?-numDisparities int? ?-blockSize int? ?-P1 int? ?-P2 int? ?-disp12MaxDiff int? ?-preFilterCap int? ?-uniquenessRatio int? ?-speckleWindowSize int? ?-speckleRange int? ?-mode int?
TCL_CMD_IMPL(OpencvStereoCreateStereoSGBM) {
    int minDisparity = 0, numDisparities = 16, blockSize = 3, P1 = 0, P2 = 0, disp12MaxDiff = 1, preFilterCap = 0, uniquenessRatio = 0, speckleWindowSize = 0, speckleRange = 0, mode = StereoSGBM::MODE_SGBM;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        if (key == "-minDisparity") Tcl_GetIntFromObj(interp, objv[i + 1], &minDisparity);
        if (key == "-numDisparities") Tcl_GetIntFromObj(interp, objv[i + 1], &numDisparities);
        if (key == "-blockSize") Tcl_GetIntFromObj(interp, objv[i + 1], &blockSize);
        if (key == "-P1") Tcl_GetIntFromObj(interp, objv[i + 1], &P1);
        if (key == "-P2") Tcl_GetIntFromObj(interp, objv[i + 1], &P2);
        if (key == "-disp12MaxDiff") Tcl_GetIntFromObj(interp, objv[i + 1], &disp12MaxDiff);
        if (key == "-preFilterCap") Tcl_GetIntFromObj(interp, objv[i + 1], &preFilterCap);
        if (key == "-uniquenessRatio") Tcl_GetIntFromObj(interp, objv[i + 1], &uniquenessRatio);
        if (key == "-speckleWindowSize") Tcl_GetIntFromObj(interp, objv[i + 1], &speckleWindowSize);
        if (key == "-speckleRange") Tcl_GetIntFromObj(interp, objv[i + 1], &speckleRange);
        if (key == "-mode") Tcl_GetIntFromObj(interp, objv[i + 1], &mode);
    }
    std::string handle = "stereosgbm_" + std::to_string(++stereosgbm_counter);
    stereosgbm_handles[handle] = StereoSGBM::create(minDisparity, numDisparities, blockSize, P1, P2, disp12MaxDiff, preFilterCap, uniquenessRatio, speckleWindowSize, speckleRange, mode);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// Skeleton stub command for stereo
TCL_CMD_IMPL(OpencvStereoInfo) {
    Tcl_SetResult(interp, (char*)"stereo module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// TCL: opencv::stereo::stereoBMCompute -handle val -left val -right val
TCL_CMD_IMPL(OpencvStereoStereoBMCompute) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-left") || !args.count("-right")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -left -right", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = stereobm_handles.find(handle);
    if (it == stereobm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid StereoBM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat left = MatWrapper::GetMatFromObj(interp, args["-left"]);
    cv::Mat right = MatWrapper::GetMatFromObj(interp, args["-right"]);
    cv::Mat disparity;
    it->second->compute(left, right, disparity);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(disparity));
    return TCL_OK;
}
// TCL: opencv::stereo::stereoSGBMCompute -handle val -left val -right val
TCL_CMD_IMPL(OpencvStereoStereoSGBMCompute) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-left") || !args.count("-right")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -left -right", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = stereosgbm_handles.find(handle);
    if (it == stereosgbm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid StereoSGBM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat left = MatWrapper::GetMatFromObj(interp, args["-left"]);
    cv::Mat right = MatWrapper::GetMatFromObj(interp, args["-right"]);
    cv::Mat disparity;
    it->second->compute(left, right, disparity);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(disparity));
    return TCL_OK;
}

// Registration function for stereo commands
extern "C" DLLEXPORT void RegisterStereoCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::stereo::info", OpencvStereoInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::createStereoBM", OpencvStereoCreateStereoBM_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::createStereoSGBM", OpencvStereoCreateStereoSGBM_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMCompute", OpencvStereoStereoBMCompute_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMCompute", OpencvStereoStereoSGBMCompute_Cmd, nullptr, nullptr);
} 