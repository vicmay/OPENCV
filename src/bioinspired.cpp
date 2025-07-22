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

// Skeleton stub command for bioinspired
TCL_CMD_IMPL(OpencvBioinspiredInfo) {
    Tcl_SetResult(interp, (char*)"bioinspired module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// Registration function for bioinspired commands
extern "C" DLLEXPORT void RegisterBioinspiredCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::createRetina", OpencvBioinspiredCreateRetina_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::info", OpencvBioinspiredInfo_Cmd, nullptr, nullptr);
} 