#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/saliency.hpp>
#include <string>

// Skeleton stub command for saliency
TCL_CMD_IMPL(OpencvSaliencyInfo) {
    Tcl_SetResult(interp, (char*)"saliency module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// Registration function for saliency commands
extern "C" DLLEXPORT void RegisterSaliencyCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::saliency::info", OpencvSaliencyInfo_Cmd, nullptr, nullptr);
} 