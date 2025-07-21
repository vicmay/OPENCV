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

// opencv::imdecode byte_array flags
static int Imdecode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "byte_array flags");
        return TCL_ERROR;
    }
    int len;
    unsigned char* bytes = (unsigned char*)Tcl_GetByteArrayFromObj(objv[1], &len);
    if (!bytes || len == 0) {
        Tcl_SetResult(interp, (char*)"Invalid or empty byte array", TCL_STATIC);
        return TCL_ERROR;
    }
    int flags;
    if (Tcl_GetIntFromObj(interp, objv[2], &flags) != TCL_OK) return TCL_ERROR;
    std::vector<uchar> buf(bytes, bytes + len);
    auto mat = std::make_shared<cv::Mat>(cv::imdecode(buf, flags));
    if (mat->empty()) {
        Tcl_SetResult(interp, (char*)"Failed to decode image", TCL_STATIC);
        return TCL_ERROR;
    }
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::imencode ext mat_handle
static int Imencode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "ext mat_handle");
        return TCL_ERROR;
    }
    const char* ext = Tcl_GetString(objv[1]);
    auto mat = get_mat(Tcl_GetString(objv[2]));
    if (!mat) {
        Tcl_SetResult(interp, (char*)"Invalid matrix handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<uchar> buf;
    bool ok = cv::imencode(ext, *mat, buf);
    if (!ok) {
        Tcl_SetResult(interp, (char*)"Failed to encode image", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, Tcl_NewByteArrayObj(buf.data(), buf.size()));
    return TCL_OK;
}

// Registration
void RegisterImgcodecsCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::imread", Imread_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imwrite", Imwrite_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imdecode", Imdecode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imencode", Imencode_Cmd, nullptr, nullptr);
} 