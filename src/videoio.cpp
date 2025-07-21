#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <string>

using namespace opencv_tcl;

// opencv::VideoCaptureCreate source
static int VideoCaptureCreate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "source");
        return TCL_ERROR;
    }
    int device;
    std::shared_ptr<cv::VideoCapture> cap;
    if (Tcl_GetIntFromObj(interp, objv[1], &device) == TCL_OK) {
        cap = std::make_shared<cv::VideoCapture>(device);
    } else {
        const char* filename = Tcl_GetString(objv[1]);
        cap = std::make_shared<cv::VideoCapture>(filename);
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
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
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
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle");
        return TCL_ERROR;
    }
    release_videocap(Tcl_GetString(objv[1]));
    return TCL_OK;
}

// opencv::VideoCaptureIsOpened cap_handle
static int VideoCaptureIsOpened_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(cap && cap->isOpened()));
    return TCL_OK;
}

// opencv::VideoCaptureGet cap_handle propId
static int VideoCaptureGet_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle propId");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    int propId;
    if (Tcl_GetIntFromObj(interp, objv[2], &propId) != TCL_OK) return TCL_ERROR;
    double val = cap ? cap->get(propId) : 0.0;
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(val));
    return TCL_OK;
}

// opencv::VideoCaptureSet cap_handle propId value
static int VideoCaptureSet_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle propId value");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    int propId; double value;
    if (Tcl_GetIntFromObj(interp, objv[2], &propId) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &value) != TCL_OK) return TCL_ERROR;
    bool ok = cap ? cap->set(propId, value) : false;
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoCaptureGrab cap_handle
static int VideoCaptureGrab_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    bool ok = cap && cap->grab();
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoCaptureRetrieve cap_handle
static int VideoCaptureRetrieve_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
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
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle source");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    if (!cap) return TCL_ERROR;
    int device;
    bool ok = false;
    if (Tcl_GetIntFromObj(interp, objv[2], &device) == TCL_OK) {
        ok = cap->open(device);
    } else {
        const char* filename = Tcl_GetString(objv[2]);
        ok = cap->open(filename);
    }
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoCaptureGetBackendName cap_handle
static int VideoCaptureGetBackendName_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    std::string name = cap ? cap->getBackendName() : "";
    Tcl_SetObjResult(interp, Tcl_NewStringObj(name.c_str(), -1));
    return TCL_OK;
}

// opencv::VideoCaptureSetExceptionMode cap_handle mode
static int VideoCaptureSetExceptionMode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle mode");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    int mode;
    if (Tcl_GetIntFromObj(interp, objv[2], &mode) != TCL_OK) return TCL_ERROR;
#if CV_VERSION_MAJOR >= 4 && CV_VERSION_MINOR >= 5
    if (cap) cap->setExceptionMode(mode);
#endif
    return cap ? TCL_OK : TCL_ERROR;
}

// opencv::VideoCaptureGetExceptionMode cap_handle
static int VideoCaptureGetExceptionMode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_handle");
        return TCL_ERROR;
    }
    auto cap = get_videocap(Tcl_GetString(objv[1]));
    int mode = 0;
#if CV_VERSION_MAJOR >= 4 && CV_VERSION_MINOR >= 5
    if (cap) mode = cap->getExceptionMode();
#endif
    Tcl_SetObjResult(interp, Tcl_NewIntObj(mode));
    return cap ? TCL_OK : TCL_ERROR;
}

// opencv::VideoWriterCreate filename fourcc fps width height
static int VideoWriterCreate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "filename fourcc fps width height");
        return TCL_ERROR;
    }
    const char* filename = Tcl_GetString(objv[1]);
    int fourcc, width, height;
    double fps;
    if (Tcl_GetIntFromObj(interp, objv[2], &fourcc) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &fps) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &width) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[5], &height) != TCL_OK) return TCL_ERROR;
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
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "writer_handle mat_handle");
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(objv[1]));
    auto mat = get_mat(Tcl_GetString(objv[2]));
    if (!writer || !mat) return TCL_ERROR;
    writer->write(*mat);
    return TCL_OK;
}

// opencv::VideoWriterRelease writer_handle
static int VideoWriterRelease_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "writer_handle");
        return TCL_ERROR;
    }
    release_videowriter(Tcl_GetString(objv[1]));
    return TCL_OK;
}

// opencv::VideoWriterIsOpened writer_handle
static int VideoWriterIsOpened_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "writer_handle");
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(objv[1]));
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(writer && writer->isOpened()));
    return TCL_OK;
}

// opencv::VideoWriterOpen writer_handle filename fourcc fps width height
static int VideoWriterOpen_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "writer_handle filename fourcc fps width height");
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(objv[1]));
    if (!writer) return TCL_ERROR;
    const char* filename = Tcl_GetString(objv[2]);
    int fourcc, width, height;
    double fps;
    if (Tcl_GetIntFromObj(interp, objv[3], &fourcc) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[4], &fps) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[5], &width) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[6], &height) != TCL_OK) return TCL_ERROR;
    bool ok = writer->open(filename, fourcc, fps, cv::Size(width, height));
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// opencv::VideoWriterGetBackendName writer_handle
static int VideoWriterGetBackendName_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "writer_handle");
        return TCL_ERROR;
    }
    auto writer = get_videowriter(Tcl_GetString(objv[1]));
    std::string name = writer ? writer->getBackendName() : "";
    Tcl_SetObjResult(interp, Tcl_NewStringObj(name.c_str(), -1));
    return TCL_OK;
}

// Registration (add new commands)
void RegisterVideoioCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureCreate", VideoCaptureCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureRead", VideoCaptureRead_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureRelease", VideoCaptureRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureIsOpened", VideoCaptureIsOpened_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureGet", VideoCaptureGet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureSet", VideoCaptureSet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureGrab", VideoCaptureGrab_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureRetrieve", VideoCaptureRetrieve_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureOpen", VideoCaptureOpen_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureGetBackendName", VideoCaptureGetBackendName_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureSetExceptionMode", VideoCaptureSetExceptionMode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoCaptureGetExceptionMode", VideoCaptureGetExceptionMode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoWriterCreate", VideoWriterCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoWriterWrite", VideoWriterWrite_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoWriterRelease", VideoWriterRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoWriterIsOpened", VideoWriterIsOpened_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoWriterOpen", VideoWriterOpen_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::VideoWriterGetBackendName", VideoWriterGetBackendName_Cmd, nullptr, nullptr);
} 