#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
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

// opencv::VideoCaptureCreate source
static int VideoCaptureCreate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    int device;
    std::shared_ptr<cv::VideoCapture> cap;
    if (args.count("-source")) {
        if (Tcl_GetIntFromObj(interp, args["-source"], &device) == TCL_OK) {
            cap = std::make_shared<cv::VideoCapture>(device);
        } else {
            const char* filename = Tcl_GetString(args["-source"]);
            cap = std::make_shared<cv::VideoCapture>(filename);
        }
    } else {
        Tcl_SetResult(interp, (char*)"Missing -source argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!cap->isOpened()) {
        Tcl_SetResult(interp, (char*)"Failed to open video source", TCL_STATIC);
        return TCL_ERROR;
    }
    auto handle = new_videocap_handle(cap);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::VideoCaptureRead cap_handle
static int VideoCaptureRead_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cap_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    if (!cap || !cap->isOpened()) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    if (!cap->read(*mat) || mat->empty()) {
        Tcl_SetResult(interp, (char*)"Failed to read frame", TCL_STATIC);
        return TCL_ERROR;
    }
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::VideoCaptureRelease cap_handle
static int VideoCaptureRelease_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cap_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    release_videocap(Tcl_GetString(args["-cap_handle"]));
    return TCL_OK;
}

// opencv::VideoCaptureIsOpened cap_handle
static int VideoCaptureIsOpened_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cap_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(cap && cap->isOpened()));
    return TCL_OK;
}

// opencv::VideoCaptureGet cap_handle propId
static int VideoCaptureGet_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle") || !args.count("-propId")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -cap_handle, -propId", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    int propId;
    if (Tcl_GetIntFromObj(interp, args["-propId"], &propId) != TCL_OK) return TCL_ERROR;
    double val = cap ? cap->get(propId) : 0.0;
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(val));
    return TCL_OK;
}

// opencv::VideoCaptureSet cap_handle propId value
static int VideoCaptureSet_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle") || !args.count("-propId") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -cap_handle, -propId, -value", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    int propId; double value;
    if (Tcl_GetIntFromObj(interp, args["-propId"], &propId) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-value"], &value) != TCL_OK) return TCL_ERROR;
    bool ok = cap ? cap->set(propId, value) : false;
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoCaptureGrab cap_handle
static int VideoCaptureGrab_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cap_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    bool ok = cap && cap->grab();
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoCaptureRetrieve cap_handle
static int VideoCaptureRetrieve_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cap_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    auto mat = std::make_shared<cv::Mat>();
    bool ok = cap && cap->retrieve(*mat);
    if (!ok || mat->empty()) {
        Tcl_SetResult(interp, (char*)"Failed to retrieve frame", TCL_STATIC);
        return TCL_ERROR;
    }
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::VideoCaptureOpen cap_handle source
static int VideoCaptureOpen_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle") || !args.count("-source")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -cap_handle, -source", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    if (!cap) return TCL_ERROR;
    int device;
    bool ok = false;
    if (Tcl_GetIntFromObj(interp, args["-source"], &device) == TCL_OK) {
        ok = cap->open(device);
    } else {
        const char* filename = Tcl_GetString(args["-source"]);
        ok = cap->open(filename);
    }
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoCaptureGetBackendName cap_handle
static int VideoCaptureGetBackendName_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cap_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    std::string name = cap ? cap->getBackendName() : "";
    Tcl_SetObjResult(interp, Tcl_NewStringObj(name.c_str(), -1));
    return TCL_OK;
}

// opencv::VideoCaptureSetExceptionMode cap_handle mode
static int VideoCaptureSetExceptionMode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle") || !args.count("-mode")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -cap_handle, -mode", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    int mode;
    if (Tcl_GetIntFromObj(interp, args["-mode"], &mode) != TCL_OK) return TCL_ERROR;
#if CV_VERSION_MAJOR >= 4 && CV_VERSION_MINOR >= 5
    if (cap) cap->setExceptionMode(mode);
#endif
    return cap ? TCL_OK : TCL_ERROR;
}

// opencv::VideoCaptureGetExceptionMode cap_handle
static int VideoCaptureGetExceptionMode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cap_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cap_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(args["-cap_handle"]));
    int mode = 0;
#if CV_VERSION_MAJOR >= 4 && CV_VERSION_MINOR >= 5
    if (cap) mode = cap->getExceptionMode();
#endif
    Tcl_SetObjResult(interp, Tcl_NewIntObj(mode));
    return cap ? TCL_OK : TCL_ERROR;
}

// opencv::VideoWriterCreate filename fourcc fps width height
static int VideoWriterCreate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    // Defensive: check for all required arguments
    if (!args.count("-filename") || !args.count("-fourcc") || !args.count("-fps") || !args.count("-width") || !args.count("-height")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -filename, -fourcc, -fps, -width, -height", TCL_STATIC);
        return TCL_ERROR;
    }

    const char* filename;
    int fourcc, width, height;
    double fps;
    if (Tcl_GetIntFromObj(interp, args["-fourcc"], &fourcc) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-fps"], &fps) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-width"], &width) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-height"], &height) != TCL_OK) return TCL_ERROR;
    filename = Tcl_GetString(args["-filename"]);
    auto writer = std::make_shared<cv::VideoWriter>(filename, fourcc, fps, cv::Size(width, height));
    if (!writer->isOpened()) {
        Tcl_SetResult(interp, (char*)"Failed to open video writer", TCL_STATIC);
        return TCL_ERROR;
    }
    auto handle = new_videowriter_handle(writer);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::VideoWriterWrite writer_handle mat_handle
static int VideoWriterWrite_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-writer_handle") || !args.count("-mat_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -writer_handle, -mat_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(args["-writer_handle"]));
    auto mat = get_mat(Tcl_GetString(args["-mat_handle"]));
    if (!writer || !mat) return TCL_ERROR;
    writer->write(*mat);
    return TCL_OK;
}

// opencv::VideoWriterRelease writer_handle
static int VideoWriterRelease_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-writer_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -writer_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    release_videowriter(Tcl_GetString(args["-writer_handle"]));
    return TCL_OK;
}

// opencv::VideoWriterIsOpened writer_handle
static int VideoWriterIsOpened_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-writer_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -writer_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(args["-writer_handle"]));
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(writer && writer->isOpened()));
    return TCL_OK;
}

// opencv::VideoWriterOpen writer_handle filename fourcc fps width height
static int VideoWriterOpen_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-writer_handle") || !args.count("-filename") || !args.count("-fourcc") || !args.count("-fps") || !args.count("-width") || !args.count("-height")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -writer_handle, -filename, -fourcc, -fps, -width, -height", TCL_STATIC);
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(args["-writer_handle"]));
    if (!writer) return TCL_ERROR;
    const char* filename;
    int fourcc, width, height;
    double fps;
    if (Tcl_GetIntFromObj(interp, args["-fourcc"], &fourcc) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-fps"], &fps) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-width"], &width) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-height"], &height) != TCL_OK) return TCL_ERROR;
    filename = Tcl_GetString(args["-filename"]);
    bool ok = writer->open(filename, fourcc, fps, cv::Size(width, height));
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoWriterGetBackendName writer_handle
static int VideoWriterGetBackendName_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-writer_handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -writer_handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(args["-writer_handle"]));
    std::string name = writer ? writer->getBackendName() : "";
    Tcl_SetObjResult(interp, Tcl_NewStringObj(name.c_str(), -1));
    return TCL_OK;
}

// Registration
void RegisterVideoioCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureCreate", VideoCaptureCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureRead", VideoCaptureRead_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureRelease", VideoCaptureRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureIsOpened", VideoCaptureIsOpened_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureGet", VideoCaptureGet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureSet", VideoCaptureSet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureGrab", VideoCaptureGrab_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureRetrieve", VideoCaptureRetrieve_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureOpen", VideoCaptureOpen_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureGetBackendName", VideoCaptureGetBackendName_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureSetExceptionMode", VideoCaptureSetExceptionMode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoCaptureGetExceptionMode", VideoCaptureGetExceptionMode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoWriterCreate", VideoWriterCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoWriterWrite", VideoWriterWrite_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoWriterRelease", VideoWriterRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoWriterIsOpened", VideoWriterIsOpened_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoWriterOpen", VideoWriterOpen_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::videoio::VideoWriterGetBackendName", VideoWriterGetBackendName_Cmd, nullptr, nullptr);
} 