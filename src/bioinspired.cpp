#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/bioinspired.hpp>
#include <string>

// Skeleton stub command for bioinspired
TCL_CMD_IMPL(OpencvBioinspiredInfo) {
    Tcl_SetResult(interp, (char*)"bioinspired module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// Registration function for bioinspired commands
extern "C" DLLEXPORT void RegisterBioinspiredCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::info", OpencvBioinspiredInfo_Cmd, nullptr, nullptr);
} 