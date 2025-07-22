#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/optflow.hpp>
#include <string>

// Skeleton stub command for optflow
TCL_CMD_IMPL(OpencvOptflowInfo) {
    Tcl_SetResult(interp, (char*)"optflow module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// Registration function for optflow commands
extern "C" DLLEXPORT void RegisterOptflowCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::optflow::info", OpencvOptflowInfo_Cmd, nullptr, nullptr);
} 