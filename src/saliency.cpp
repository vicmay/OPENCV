#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/saliency.hpp>
#include <opencv2/saliency/saliencySpecializedClasses.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::saliency;

// Handle management for saliency algorithms
static std::unordered_map<std::string, Ptr<StaticSaliencySpectralResidual>> spectral_handles;
static int spectral_counter = 0;
static std::unordered_map<std::string, Ptr<StaticSaliencyFineGrained>> finegrained_handles;
static int finegrained_counter = 0;
static std::unordered_map<std::string, Ptr<MotionSaliencyBinWangApr2014>> motion_handles;
static int motion_counter = 0;
static std::unordered_map<std::string, Ptr<ObjectnessBING>> objectness_handles;
static int objectness_counter = 0;

// TCL: opencv::saliency::createSpectralResidual
TCL_CMD_IMPL(OpencvSaliencyCreateSpectralResidual) {
    std::string handle = "spectral_" + std::to_string(++spectral_counter);
    spectral_handles[handle] = StaticSaliencySpectralResidual::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::saliency::createFineGrained
TCL_CMD_IMPL(OpencvSaliencyCreateFineGrained) {
    std::string handle = "finegrained_" + std::to_string(++finegrained_counter);
    finegrained_handles[handle] = StaticSaliencyFineGrained::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::saliency::createMotionBinWangApr2014
TCL_CMD_IMPL(OpencvSaliencyCreateMotionBinWangApr2014) {
    std::string handle = "motion_" + std::to_string(++motion_counter);
    motion_handles[handle] = MotionSaliencyBinWangApr2014::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::saliency::createObjectnessBING
TCL_CMD_IMPL(OpencvSaliencyCreateObjectnessBING) {
    std::string handle = "objectness_" + std::to_string(++objectness_counter);
    objectness_handles[handle] = ObjectnessBING::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// Skeleton stub command for saliency
TCL_CMD_IMPL(OpencvSaliencyInfo) {
    Tcl_SetResult(interp, (char*)"saliency module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// Registration function for saliency commands
extern "C" DLLEXPORT void RegisterSaliencyCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::saliency::info", OpencvSaliencyInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createSpectralResidual", OpencvSaliencyCreateSpectralResidual_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createFineGrained", OpencvSaliencyCreateFineGrained_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createMotionBinWangApr2014", OpencvSaliencyCreateMotionBinWangApr2014_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createObjectnessBING", OpencvSaliencyCreateObjectnessBING_Cmd, nullptr, nullptr);
} 