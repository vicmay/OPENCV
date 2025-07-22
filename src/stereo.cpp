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

// Helper: parse Rect from Tcl list
static cv::Rect ParseRectFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    Tcl_Obj** elems;
    int len;
    if (Tcl_ListObjGetElements(interp, obj, &len, &elems) != TCL_OK || len != 4) return cv::Rect();
    int x, y, w, h;
    Tcl_GetIntFromObj(interp, elems[0], &x);
    Tcl_GetIntFromObj(interp, elems[1], &y);
    Tcl_GetIntFromObj(interp, elems[2], &w);
    Tcl_GetIntFromObj(interp, elems[3], &h);
    return cv::Rect(x, y, w, h);
}
static Tcl_Obj* RectToObj(Tcl_Interp* interp, const cv::Rect& r) {
    Tcl_Obj* list = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(r.x));
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(r.y));
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(r.width));
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(r.height));
    return list;
}
#define STEREOBM_GETSET_INT(NAME, GET, SET) \
TCL_CMD_IMPL(OpencvStereoBM##NAME) { \
    std::map<std::string, Tcl_Obj*> args; \
    for (int i = 1; i + 1 < objc; i += 2) { \
        std::string key = Tcl_GetString(objv[i]); \
        args[key] = objv[i + 1]; \
    } \
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = stereobm_handles.find(handle); \
    if (it == stereobm_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid StereoBM handle", TCL_STATIC); return TCL_ERROR; } \
    if (args.count("-value")) { int v; Tcl_GetIntFromObj(interp, args["-value"], &v); it->second->SET(v); } \
    Tcl_SetObjResult(interp, Tcl_NewIntObj(it->second->GET())); \
    return TCL_OK; }
#define STEREOBM_GETSET_RECT(NAME, GET, SET) \
TCL_CMD_IMPL(OpencvStereoBM##NAME) { \
    std::map<std::string, Tcl_Obj*> args; \
    for (int i = 1; i + 1 < objc; i += 2) { \
        std::string key = Tcl_GetString(objv[i]); \
        args[key] = objv[i + 1]; \
    } \
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = stereobm_handles.find(handle); \
    if (it == stereobm_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid StereoBM handle", TCL_STATIC); return TCL_ERROR; } \
    if (args.count("-value")) { it->second->SET(ParseRectFromObj(interp, args["-value"])); } \
    Tcl_SetObjResult(interp, RectToObj(interp, it->second->GET())); \
    return TCL_OK; }
// StereoBM int params
STEREOBM_GETSET_INT(BlockSize, getBlockSize, setBlockSize)
STEREOBM_GETSET_INT(Disp12MaxDiff, getDisp12MaxDiff, setDisp12MaxDiff)
STEREOBM_GETSET_INT(MinDisparity, getMinDisparity, setMinDisparity)
STEREOBM_GETSET_INT(NumDisparities, getNumDisparities, setNumDisparities)
STEREOBM_GETSET_INT(SpeckleRange, getSpeckleRange, setSpeckleRange)
STEREOBM_GETSET_INT(SpeckleWindowSize, getSpeckleWindowSize, setSpeckleWindowSize)
STEREOBM_GETSET_INT(UniquenessRatio, getUniquenessRatio, setUniquenessRatio)
STEREOBM_GETSET_INT(PreFilterCap, getPreFilterCap, setPreFilterCap)
STEREOBM_GETSET_INT(PreFilterSize, getPreFilterSize, setPreFilterSize)
STEREOBM_GETSET_INT(PreFilterType, getPreFilterType, setPreFilterType)
STEREOBM_GETSET_INT(SmallerBlockSize, getSmallerBlockSize, setSmallerBlockSize)
STEREOBM_GETSET_INT(TextureThreshold, getTextureThreshold, setTextureThreshold)
// StereoBM Rect params
STEREOBM_GETSET_RECT(ROI1, getROI1, setROI1)
STEREOBM_GETSET_RECT(ROI2, getROI2, setROI2)
// StereoSGBM int params
#define STEREOSGBM_GETSET_INT(NAME, GET, SET) \
TCL_CMD_IMPL(OpencvStereoSGBM##NAME) { \
    std::map<std::string, Tcl_Obj*> args; \
    for (int i = 1; i + 1 < objc; i += 2) { \
        std::string key = Tcl_GetString(objv[i]); \
        args[key] = objv[i + 1]; \
    } \
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = stereosgbm_handles.find(handle); \
    if (it == stereosgbm_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid StereoSGBM handle", TCL_STATIC); return TCL_ERROR; } \
    if (args.count("-value")) { int v; Tcl_GetIntFromObj(interp, args["-value"], &v); it->second->SET(v); } \
    Tcl_SetObjResult(interp, Tcl_NewIntObj(it->second->GET())); \
    return TCL_OK; }
STEREOSGBM_GETSET_INT(BlockSize, getBlockSize, setBlockSize)
STEREOSGBM_GETSET_INT(Disp12MaxDiff, getDisp12MaxDiff, setDisp12MaxDiff)
STEREOSGBM_GETSET_INT(MinDisparity, getMinDisparity, setMinDisparity)
STEREOSGBM_GETSET_INT(NumDisparities, getNumDisparities, setNumDisparities)
STEREOSGBM_GETSET_INT(SpeckleRange, getSpeckleRange, setSpeckleRange)
STEREOSGBM_GETSET_INT(SpeckleWindowSize, getSpeckleWindowSize, setSpeckleWindowSize)
STEREOSGBM_GETSET_INT(UniquenessRatio, getUniquenessRatio, setUniquenessRatio)
STEREOSGBM_GETSET_INT(PreFilterCap, getPreFilterCap, setPreFilterCap)
STEREOSGBM_GETSET_INT(P1, getP1, setP1)
STEREOSGBM_GETSET_INT(P2, getP2, setP2)
STEREOSGBM_GETSET_INT(Mode, getMode, setMode)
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
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetBlockSize", OpencvStereoBMBlockSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetBlockSize", OpencvStereoBMBlockSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetDisp12MaxDiff", OpencvStereoBMDisp12MaxDiff_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetDisp12MaxDiff", OpencvStereoBMDisp12MaxDiff_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetMinDisparity", OpencvStereoBMMinDisparity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetMinDisparity", OpencvStereoBMMinDisparity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetNumDisparities", OpencvStereoBMNumDisparities_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetNumDisparities", OpencvStereoBMNumDisparities_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetSpeckleRange", OpencvStereoBMSpeckleRange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetSpeckleRange", OpencvStereoBMSpeckleRange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetSpeckleWindowSize", OpencvStereoBMSpeckleWindowSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetSpeckleWindowSize", OpencvStereoBMSpeckleWindowSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetUniquenessRatio", OpencvStereoBMUniquenessRatio_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetUniquenessRatio", OpencvStereoBMUniquenessRatio_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetPreFilterCap", OpencvStereoBMPreFilterCap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetPreFilterCap", OpencvStereoBMPreFilterCap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetPreFilterSize", OpencvStereoBMPreFilterSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetPreFilterSize", OpencvStereoBMPreFilterSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetPreFilterType", OpencvStereoBMPreFilterType_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetPreFilterType", OpencvStereoBMPreFilterType_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetSmallerBlockSize", OpencvStereoBMSmallerBlockSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetSmallerBlockSize", OpencvStereoBMSmallerBlockSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetTextureThreshold", OpencvStereoBMTextureThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetTextureThreshold", OpencvStereoBMTextureThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetROI1", OpencvStereoBMROI1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetROI1", OpencvStereoBMROI1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMGetROI2", OpencvStereoBMROI2_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoBMSetROI2", OpencvStereoBMROI2_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetBlockSize", OpencvStereoSGBMBlockSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetBlockSize", OpencvStereoSGBMBlockSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetDisp12MaxDiff", OpencvStereoSGBMDisp12MaxDiff_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetDisp12MaxDiff", OpencvStereoSGBMDisp12MaxDiff_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetMinDisparity", OpencvStereoSGBMMinDisparity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetMinDisparity", OpencvStereoSGBMMinDisparity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetNumDisparities", OpencvStereoSGBMNumDisparities_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetNumDisparities", OpencvStereoSGBMNumDisparities_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetSpeckleRange", OpencvStereoSGBMSpeckleRange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetSpeckleRange", OpencvStereoSGBMSpeckleRange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetSpeckleWindowSize", OpencvStereoSGBMSpeckleWindowSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetSpeckleWindowSize", OpencvStereoSGBMSpeckleWindowSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetUniquenessRatio", OpencvStereoSGBMUniquenessRatio_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetUniquenessRatio", OpencvStereoSGBMUniquenessRatio_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetPreFilterCap", OpencvStereoSGBMPreFilterCap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetPreFilterCap", OpencvStereoSGBMPreFilterCap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetP1", OpencvStereoSGBMP1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetP1", OpencvStereoSGBMP1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetP2", OpencvStereoSGBMP2_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetP2", OpencvStereoSGBMP2_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMGetMode", OpencvStereoSGBMMode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereo::stereoSGBMSetMode", OpencvStereoSGBMMode_Cmd, nullptr, nullptr);
} 