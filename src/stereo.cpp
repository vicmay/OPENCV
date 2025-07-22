#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/stereo.hpp>
#include <string>

// Skeleton stub command for stereo
TCL_CMD_IMPL(OpencvStereoInfo) {
    Tcl_SetResult(interp, (char*)"stereo module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// Registration function for stereo commands
extern "C" DLLEXPORT void RegisterStereoCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::stereo::info", OpencvStereoInfo_Cmd, nullptr, nullptr);
} 