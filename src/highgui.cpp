#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <string>

using namespace opencv_tcl;

// opencv::imshow windowName mat_handle
static int Imshow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName mat_handle");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    auto mat = get_mat(Tcl_GetString(objv[2]));
    if (!mat) return TCL_ERROR;
    cv::imshow(window, *mat);
    return TCL_OK;
}

// opencv::waitKey delay
static int WaitKey_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "delay");
        return TCL_ERROR;
    }
    int delay;
    if (Tcl_GetIntFromObj(interp, objv[1], &delay) != TCL_OK) return TCL_ERROR;
    int key = cv::waitKey(delay);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(key));
    return TCL_OK;
}

// opencv::destroyAllWindows
static int DestroyAllWindows_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 1) {
        Tcl_WrongNumArgs(interp, 1, objv, "");
        return TCL_ERROR;
    }
    cv::destroyAllWindows();
    return TCL_OK;
}

// opencv::destroyWindow windowName
static int DestroyWindow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    cv::destroyWindow(window);
    return TCL_OK;
}

// opencv::moveWindow windowName x y
static int MoveWindow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName x y");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    int x, y;
    if (Tcl_GetIntFromObj(interp, objv[2], &x) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &y) != TCL_OK) return TCL_ERROR;
    cv::moveWindow(window, x, y);
    return TCL_OK;
}

// opencv::resizeWindow windowName width height
static int ResizeWindow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName width height");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    int w, h;
    if (Tcl_GetIntFromObj(interp, objv[2], &w) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &h) != TCL_OK) return TCL_ERROR;
    cv::resizeWindow(window, w, h);
    return TCL_OK;
}

// opencv::setWindowTitle windowName title
static int SetWindowTitle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName title");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    const char* title = Tcl_GetString(objv[2]);
    cv::setWindowTitle(window, title);
    return TCL_OK;
}

// Registration
void RegisterHighguiCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::imshow", Imshow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::waitKey", WaitKey_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::destroyAllWindows", DestroyAllWindows_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::destroyWindow", DestroyWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::moveWindow", MoveWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::resizeWindow", ResizeWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::setWindowTitle", SetWindowTitle_Cmd, nullptr, nullptr);
} 