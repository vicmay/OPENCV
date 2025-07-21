#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <string>
#include <unordered_map>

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

// opencv::namedWindow windowName [flags]
static int NamedWindow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName ?flags?");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    int flags = cv::WINDOW_AUTOSIZE;
    if (objc == 3) Tcl_GetIntFromObj(interp, objv[2], &flags);
    cv::namedWindow(window, flags);
    return TCL_OK;
}

// opencv::setWindowProperty windowName prop value
static int SetWindowProperty_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName prop value");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    int prop, value;
    if (Tcl_GetIntFromObj(interp, objv[2], &prop) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &value) != TCL_OK) return TCL_ERROR;
    cv::setWindowProperty(window, prop, value);
    return TCL_OK;
}

// opencv::getWindowProperty windowName prop
static int GetWindowProperty_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName prop");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    int prop;
    if (Tcl_GetIntFromObj(interp, objv[2], &prop) != TCL_OK) return TCL_ERROR;
    double val = cv::getWindowProperty(window, prop);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(val));
    return TCL_OK;
}

// opencv::createTrackbar trackbarName windowName value max
static int CreateTrackbar_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "trackbarName windowName value max");
        return TCL_ERROR;
    }
    const char* trackbar = Tcl_GetString(objv[1]);
    const char* window = Tcl_GetString(objv[2]);
    int value, maxval;
    if (Tcl_GetIntFromObj(interp, objv[3], &value) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &maxval) != TCL_OK) return TCL_ERROR;
    // No callback for now; just use nullptr
    cv::createTrackbar(trackbar, window, &value, maxval, nullptr);
    return TCL_OK;
}

// opencv::setTrackbarPos trackbarName windowName value
static int SetTrackbarPos_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "trackbarName windowName value");
        return TCL_ERROR;
    }
    const char* trackbar = Tcl_GetString(objv[1]);
    const char* window = Tcl_GetString(objv[2]);
    int value;
    if (Tcl_GetIntFromObj(interp, objv[3], &value) != TCL_OK) return TCL_ERROR;
    cv::setTrackbarPos(trackbar, window, value);
    return TCL_OK;
}

// opencv::getTrackbarPos trackbarName windowName
static int GetTrackbarPos_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "trackbarName windowName");
        return TCL_ERROR;
    }
    const char* trackbar = Tcl_GetString(objv[1]);
    const char* window = Tcl_GetString(objv[2]);
    int pos = cv::getTrackbarPos(trackbar, window);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(pos));
    return TCL_OK;
}

// --- Mouse callback support ---
static std::unordered_map<std::string, Tcl_Obj*> mouse_callbacks;

static void tcl_mouse_callback(int event, int x, int y, int flags, void* userdata) {
    auto* cbinfo = static_cast<std::pair<Tcl_Interp*, std::string>*>(userdata);
    Tcl_Interp* interp = cbinfo->first;
    const std::string& window = cbinfo->second;
    auto it = mouse_callbacks.find(window);
    if (it == mouse_callbacks.end() || !interp) return;
    Tcl_Obj* callback = it->second;
    if (!callback) return;
    Tcl_IncrRefCount(callback);
    Tcl_Obj* argv[6];
    argv[0] = callback;
    argv[1] = Tcl_NewIntObj(event);
    argv[2] = Tcl_NewIntObj(x);
    argv[3] = Tcl_NewIntObj(y);
    argv[4] = Tcl_NewIntObj(flags);
    argv[5] = Tcl_NewStringObj(window.c_str(), -1);
    for (int i = 1; i <= 5; ++i) Tcl_IncrRefCount(argv[i]);
    Tcl_EvalObjv(interp, 6, argv, TCL_EVAL_GLOBAL);
    for (int i = 1; i <= 5; ++i) Tcl_DecrRefCount(argv[i]);
    Tcl_DecrRefCount(callback);
}

// opencv::setMouseCallback windowName callbackProc
static int SetMouseCallback_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName callbackProc");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    Tcl_Obj* callback = objv[2];
    // Remove previous callback if any
    auto it = mouse_callbacks.find(window);
    if (it != mouse_callbacks.end()) {
        Tcl_DecrRefCount(it->second);
        mouse_callbacks.erase(it);
    }
    // Store new callback
    Tcl_IncrRefCount(callback);
    mouse_callbacks[window] = callback;
    // Allocate userdata for callback
    auto* cbinfo = new std::pair<Tcl_Interp*, std::string>(interp, window);
    cv::setMouseCallback(window, tcl_mouse_callback, cbinfo);
    return TCL_OK;
}

// opencv::selectROI windowName image_handle
static int SelectROI_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName mat_handle");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    auto mat = get_mat(Tcl_GetString(objv[2]));
    if (!mat) return TCL_ERROR;
    cv::Rect roi = cv::selectROI(window, *mat);
    Tcl_Obj* list = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.x));
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.y));
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.width));
    Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.height));
    Tcl_SetObjResult(interp, list);
    return TCL_OK;
}

// opencv::selectROIs windowName image_handle
static int SelectROIs_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "windowName mat_handle");
        return TCL_ERROR;
    }
    const char* window = Tcl_GetString(objv[1]);
    auto mat = get_mat(Tcl_GetString(objv[2]));
    if (!mat) return TCL_ERROR;
    std::vector<cv::Rect> rois;
    cv::selectROIs(window, *mat, rois);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& roi : rois) {
        Tcl_Obj* list = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.x));
        Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.y));
        Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.width));
        Tcl_ListObjAppendElement(interp, list, Tcl_NewIntObj(roi.height));
        Tcl_ListObjAppendElement(interp, result, list);
    }
    Tcl_SetObjResult(interp, result);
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
    Tcl_CreateObjCommand(interp, "opencv::namedWindow", NamedWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::setWindowProperty", SetWindowProperty_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::getWindowProperty", GetWindowProperty_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createTrackbar", CreateTrackbar_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::setTrackbarPos", SetTrackbarPos_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::getTrackbarPos", GetTrackbarPos_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::setMouseCallback", SetMouseCallback_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::selectROI", SelectROI_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::selectROIs", SelectROIs_Cmd, nullptr, nullptr);
} 