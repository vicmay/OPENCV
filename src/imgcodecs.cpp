#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <vector>
#include <string>

using namespace opencv_tcl;

// opencv::imread filename [flags]
static int Imread_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "filename ?flags?");
        return TCL_ERROR;
    }
    const char* filename = Tcl_GetString(objv[1]);
    int flags = cv::IMREAD_COLOR;
    if (objc == 3) Tcl_GetIntFromObj(interp, objv[2], &flags);
    auto mat = std::make_shared<cv::Mat>(cv::imread(filename, flags));
    if (mat->empty()) {
        Tcl_SetResult(interp, (char*)"Failed to load image", TCL_STATIC);
        return TCL_ERROR;
    }
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::imwrite filename mat_handle
static int Imwrite_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "filename mat_handle");
        return TCL_ERROR;
    }
    const char* filename = Tcl_GetString(objv[1]);
    auto mat = get_mat(Tcl_GetString(objv[2]));
    if (!mat) return TCL_ERROR;
    bool ok = cv::imwrite(filename, *mat);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// Registration
void RegisterImgcodecsCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::imread", Imread_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imwrite", Imwrite_Cmd, nullptr, nullptr);
    // imdecode, imencode can be added as needed
} 