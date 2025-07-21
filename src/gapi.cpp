#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/gapi.hpp>
#include <opencv2/gapi/core.hpp>
#include <opencv2/gapi/imgproc.hpp>
#include <opencv2/gapi/infer.hpp>
#include <opencv2/gapi/cpu/gcpukernel.hpp>
#include <string>

// Skeleton: opencv::gapiVersion
TCL_CMD_IMPL(OpencvGapiVersion) {
    if (objc != 1) {
        Tcl_WrongNumArgs(interp, 1, objv, "");
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, Tcl_NewStringObj(CV_VERSION, -1));
    return TCL_OK;
}

extern "C" DLLEXPORT void RegisterGapiCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::gapiVersion", OpencvGapiVersion_Cmd, nullptr, nullptr);
} 