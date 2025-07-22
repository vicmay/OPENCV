#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/bioinspired.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::bioinspired;

// Handle management for Retina objects
static std::unordered_map<std::string, Ptr<Retina>> retina_handles;
static int retina_counter = 0;

// TCL: opencv::bioinspired::createRetina -inputSize {width height} ?-colorMode bool? ?-colorSamplingMethod int? ?-useRetinaLogSampling bool? ?-reductionFactor double? ?-samplingStrength double?
TCL_CMD_IMPL(OpencvBioinspiredCreateRetina) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-inputSize {width height} ?-colorMode bool? ?-colorSamplingMethod int? ?-useRetinaLogSampling bool? ?-reductionFactor double? ?-samplingStrength double?");
        return TCL_ERROR;
    }
    // Parse named arguments
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-inputSize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -inputSize", TCL_STATIC);
        return TCL_ERROR;
    }
    // Parse inputSize
    int width = 0, height = 0;
    Tcl_Obj* sizeList = args["-inputSize"];
    int len = 0;
    Tcl_ListObjLength(interp, sizeList, &len);
    if (len != 2) {
        Tcl_SetResult(interp, (char*)"-inputSize must be a list of two integers", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_Obj* wObj; Tcl_Obj* hObj;
    Tcl_ListObjIndex(interp, sizeList, 0, &wObj);
    Tcl_ListObjIndex(interp, sizeList, 1, &hObj);
    Tcl_GetIntFromObj(interp, wObj, &width);
    Tcl_GetIntFromObj(interp, hObj, &height);
    Size inputSize(width, height);
    // Optional arguments
    bool colorMode = true;
    int colorSamplingMethod = RETINA_COLOR_BAYER;
    bool useRetinaLogSampling = false;
    double reductionFactor = 1.0;
    double samplingStrength = 10.0;
    if (args.count("-colorMode")) Tcl_GetBooleanFromObj(interp, args["-colorMode"], &colorMode);
    if (args.count("-colorSamplingMethod")) Tcl_GetIntFromObj(interp, args["-colorSamplingMethod"], &colorSamplingMethod);
    if (args.count("-useRetinaLogSampling")) Tcl_GetBooleanFromObj(interp, args["-useRetinaLogSampling"], &useRetinaLogSampling);
    if (args.count("-reductionFactor")) Tcl_GetDoubleFromObj(interp, args["-reductionFactor"], &reductionFactor);
    if (args.count("-samplingStrength")) Tcl_GetDoubleFromObj(interp, args["-samplingStrength"], &samplingStrength);
    // Create Retina
    Ptr<Retina> retina = Retina::create(inputSize, colorMode, colorSamplingMethod, useRetinaLogSampling, reductionFactor, samplingStrength);
    std::string handle = "retina_" + std::to_string(++retina_counter);
    retina_handles[handle] = retina;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaRun -handle val -input val
TCL_CMD_IMPL(OpencvBioinspiredRetinaRun) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat input = MatWrapper::GetMatFromObj(interp, args["-input"]);
    it->second->run(input);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetParvo -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetParvo) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat out;
    it->second->getParvo(out);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetMagno -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetMagno) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat out;
    it->second->getMagno(out);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaClearBuffers -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaClearBuffers) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    it->second->clearBuffers();
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetInputSize -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetInputSize) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Size sz = it->second->getInputSize();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.width));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.height));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetOutputSize -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetOutputSize) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Size sz = it->second->getOutputSize();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.width));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.height));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaPrintSetup -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaPrintSetup) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string setup = it->second->printSetup();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(setup.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetParameters -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetParameters) {
    Tcl_SetResult(interp, (char*)"retinaGetParameters not yet implemented (struct conversion needed)", TCL_STATIC);
    return TCL_ERROR;
}

// Skeleton stub command for bioinspired
TCL_CMD_IMPL(OpencvBioinspiredInfo) {
    Tcl_SetResult(interp, (char*)"bioinspired module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// Registration function for bioinspired commands
extern "C" DLLEXPORT void RegisterBioinspiredCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::createRetina", OpencvBioinspiredCreateRetina_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaRun", OpencvBioinspiredRetinaRun_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetParvo", OpencvBioinspiredRetinaGetParvo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetMagno", OpencvBioinspiredRetinaGetMagno_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaClearBuffers", OpencvBioinspiredRetinaClearBuffers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetInputSize", OpencvBioinspiredRetinaGetInputSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetOutputSize", OpencvBioinspiredRetinaGetOutputSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaPrintSetup", OpencvBioinspiredRetinaPrintSetup_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetParameters", OpencvBioinspiredRetinaGetParameters_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::info", OpencvBioinspiredInfo_Cmd, nullptr, nullptr);
} 