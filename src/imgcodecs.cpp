#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <vector>
#include <string>

using namespace opencv_tcl;

// Helper: parse named arguments (add if not present)
static int parse_named_args(Tcl_Interp* interp, int objc, Tcl_Obj *const objv[], std::map<std::string, Tcl_Obj*>& args, int start=1) {
    for (int i = start; i < objc; i += 2) {
        if (i+1 >= objc) {
            Tcl_SetResult(interp, (char*)"Missing value for argument", TCL_STATIC);
            return TCL_ERROR;
        }
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i+1];
    }
    return TCL_OK;
}

// opencv::imread filename [flags]
static int Imread_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    const char* filename = nullptr;
    int flags = cv::IMREAD_COLOR;

    if (args.count("-filename")) {
        filename = Tcl_GetString(args["-filename"]);
    } else {
        Tcl_WrongNumArgs(interp, 1, objv, "opencv::imgcodecs::imread -filename val ?-flags val?");
        return TCL_ERROR;
    }

    if (args.count("-flags")) {
        if (Tcl_GetIntFromObj(interp, args["-flags"], &flags) != TCL_OK) {
            Tcl_SetResult(interp, (char*)"Invalid flags value", TCL_STATIC);
            return TCL_ERROR;
        }
    }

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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    const char* filename = nullptr;
    std::shared_ptr<cv::Mat> mat;

    if (args.count("-filename")) {
        filename = Tcl_GetString(args["-filename"]);
    } else {
        Tcl_WrongNumArgs(interp, 1, objv, "opencv::imgcodecs::imwrite -filename val -mat mat_handle");
        return TCL_ERROR;
    }

    if (args.count("-mat")) {
        mat = get_mat(Tcl_GetString(args["-mat"]));
        if (!mat) {
            Tcl_SetResult(interp, (char*)"Invalid matrix handle", TCL_STATIC);
            return TCL_ERROR;
        }
    } else {
        Tcl_WrongNumArgs(interp, 1, objv, "opencv::imgcodecs::imwrite -filename val -mat mat_handle");
        return TCL_ERROR;
    }

    bool ok = cv::imwrite(filename, *mat);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::imdecode byte_array flags
static int Imdecode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    int len;
    unsigned char* bytes = nullptr;
    int flags;

    if (args.count("-byte_array")) {
        bytes = (unsigned char*)Tcl_GetByteArrayFromObj(args["-byte_array"], &len);
        if (!bytes || len == 0) {
            Tcl_SetResult(interp, (char*)"Invalid or empty byte array", TCL_STATIC);
            return TCL_ERROR;
        }
    } else {
        Tcl_WrongNumArgs(interp, 1, objv, "opencv::imgcodecs::imdecode -byte_array val -flags val");
        return TCL_ERROR;
    }

    if (args.count("-flags")) {
        if (Tcl_GetIntFromObj(interp, args["-flags"], &flags) != TCL_OK) {
            Tcl_SetResult(interp, (char*)"Invalid flags value", TCL_STATIC);
            return TCL_ERROR;
        }
    } else {
        Tcl_WrongNumArgs(interp, 1, objv, "opencv::imgcodecs::imdecode -byte_array val -flags val");
        return TCL_ERROR;
    }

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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    const char* ext = nullptr;
    std::shared_ptr<cv::Mat> mat;

    if (args.count("-ext")) {
        ext = Tcl_GetString(args["-ext"]);
    } else {
        Tcl_WrongNumArgs(interp, 1, objv, "opencv::imgcodecs::imencode -ext val -mat mat_handle");
        return TCL_ERROR;
    }

    if (args.count("-mat")) {
        mat = get_mat(Tcl_GetString(args["-mat"]));
        if (!mat) {
            Tcl_SetResult(interp, (char*)"Invalid matrix handle", TCL_STATIC);
            return TCL_ERROR;
        }
    } else {
        Tcl_WrongNumArgs(interp, 1, objv, "opencv::imgcodecs::imencode -ext val -mat mat_handle");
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
    Tcl_CreateObjCommand(interp, "opencv::imgcodecs::imread", Imread_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgcodecs::imwrite", Imwrite_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgcodecs::imdecode", Imdecode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgcodecs::imencode", Imencode_Cmd, nullptr, nullptr);
} 