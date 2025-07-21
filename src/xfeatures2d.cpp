#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/xfeatures2d.hpp>
#include <unordered_map>
#include <string>

// Handle management for xfeatures2d objects
static std::unordered_map<std::string, cv::Ptr<cv::xfeatures2d::SURF>> surf_handles;
static int surf_counter = 0;

// opencv::xfeatures2dSURFCreate hessianThreshold nOctaves nOctaveLayers extended upright
TCL_CMD_IMPL(OpencvXfeatures2dSURFCreate) {
    if (objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "hessianThreshold nOctaves nOctaveLayers extended upright");
        return TCL_ERROR;
    }
    double hessianThreshold; int nOctaves, nOctaveLayers, extended, upright;
    if (Tcl_GetDoubleFromObj(interp, objv[1], &hessianThreshold) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[2], &nOctaves) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &nOctaveLayers) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &extended) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[5], &upright) != TCL_OK) return TCL_ERROR;
    auto surf = cv::xfeatures2d::SURF::create(hessianThreshold, nOctaves, nOctaveLayers, extended != 0, upright != 0);
    std::string handle = "surf_" + std::to_string(++surf_counter);
    surf_handles[handle] = surf;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

extern "C" DLLEXPORT void RegisterXfeatures2dCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::xfeatures2dSURFCreate", OpencvXfeatures2dSURFCreate_Cmd, nullptr, nullptr);
} 