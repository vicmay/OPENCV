#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/gapi.hpp>
#include <string>

// TCL: opencv::gapi::info
TCL_CMD_IMPL(OpencvGapiInfo) {
    Tcl_SetObjResult(interp, Tcl_NewStringObj("OpenCV G-API TCL binding loaded (skeleton)", -1));
    return TCL_OK;
}

// Registration function for gapi commands
extern "C" DLLEXPORT void RegisterGapiCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::gapi::info", OpencvGapiInfo_Cmd, nullptr, nullptr);
} 