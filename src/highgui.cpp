#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <string>
#include <unordered_map>
#include <map> // Added for parse_named_args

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

// opencv::imshow windowName mat_handle
static int Imshow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_mat = args.find("-mat");

    if (it_window == args.end() || it_mat == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -mat val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    auto mat = get_mat(Tcl_GetString(it_mat->second));
    if (!mat) return TCL_ERROR;
    cv::imshow(window, *mat);
    return TCL_OK;
}

// opencv::waitKey delay
static int WaitKey_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_delay = args.find("-delay");

    if (it_delay == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-delay val?");
        return TCL_ERROR;
    }

    int delay;
    if (Tcl_GetIntFromObj(interp, it_delay->second, &delay) != TCL_OK) return TCL_ERROR;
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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_x = args.find("-x");
    auto it_y = args.find("-y");

    if (it_window == args.end() || it_x == args.end() || it_y == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -x val -y val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    int x, y;
    if (Tcl_GetIntFromObj(interp, it_x->second, &x) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, it_y->second, &y) != TCL_OK) return TCL_ERROR;
    cv::moveWindow(window, x, y);
    return TCL_OK;
}

// opencv::resizeWindow windowName width height
static int ResizeWindow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_width = args.find("-width");
    auto it_height = args.find("-height");

    if (it_window == args.end() || it_width == args.end() || it_height == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -width val -height val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    int w, h;
    if (Tcl_GetIntFromObj(interp, it_width->second, &w) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, it_height->second, &h) != TCL_OK) return TCL_ERROR;
    cv::resizeWindow(window, w, h);
    return TCL_OK;
}

// opencv::setWindowTitle windowName title
static int SetWindowTitle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_title = args.find("-title");

    if (it_window == args.end() || it_title == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -title val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    const char* title = Tcl_GetString(it_title->second);
    cv::setWindowTitle(window, title);
    return TCL_OK;
}

// opencv::namedWindow windowName [flags]
static int NamedWindow_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_flags = args.find("-flags");

    if (it_window == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val ?-flags val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    int flags = cv::WINDOW_AUTOSIZE;
    if (it_flags != args.end()) Tcl_GetIntFromObj(interp, it_flags->second, &flags);
    cv::namedWindow(window, flags);
    return TCL_OK;
}

// opencv::setWindowProperty windowName prop value
static int SetWindowProperty_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_prop = args.find("-prop");
    auto it_value = args.find("-value");

    if (it_window == args.end() || it_prop == args.end() || it_value == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -prop val -value val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    int prop, value;
    if (Tcl_GetIntFromObj(interp, it_prop->second, &prop) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, it_value->second, &value) != TCL_OK) return TCL_ERROR;
    cv::setWindowProperty(window, prop, value);
    return TCL_OK;
}

// opencv::getWindowProperty windowName prop
static int GetWindowProperty_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_prop = args.find("-prop");

    if (it_window == args.end() || it_prop == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -prop val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    int prop;
    if (Tcl_GetIntFromObj(interp, it_prop->second, &prop) != TCL_OK) return TCL_ERROR;
    double val = cv::getWindowProperty(window, prop);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(val));
    return TCL_OK;
}

// opencv::createTrackbar trackbarName windowName value max
static int CreateTrackbar_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_trackbar = args.find("-trackbarName");
    auto it_window = args.find("-windowName");
    auto it_value = args.find("-value");
    auto it_max = args.find("-max");

    if (it_trackbar == args.end() || it_window == args.end() || it_value == args.end() || it_max == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-trackbarName val -windowName val -value val -max val?");
        return TCL_ERROR;
    }

    const char* trackbar = Tcl_GetString(it_trackbar->second);
    const char* window = Tcl_GetString(it_window->second);
    int value, maxval;
    if (Tcl_GetIntFromObj(interp, it_value->second, &value) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, it_max->second, &maxval) != TCL_OK) return TCL_ERROR;
    // No callback for now; just use nullptr
    cv::createTrackbar(trackbar, window, &value, maxval, nullptr);
    return TCL_OK;
}

// opencv::setTrackbarPos trackbarName windowName value
static int SetTrackbarPos_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_trackbar = args.find("-trackbarName");
    auto it_window = args.find("-windowName");
    auto it_value = args.find("-value");

    if (it_trackbar == args.end() || it_window == args.end() || it_value == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-trackbarName val -windowName val -value val?");
        return TCL_ERROR;
    }

    const char* trackbar = Tcl_GetString(it_trackbar->second);
    const char* window = Tcl_GetString(it_window->second);
    int value;
    if (Tcl_GetIntFromObj(interp, it_value->second, &value) != TCL_OK) return TCL_ERROR;
    cv::setTrackbarPos(trackbar, window, value);
    return TCL_OK;
}

// opencv::getTrackbarPos trackbarName windowName
static int GetTrackbarPos_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_trackbar = args.find("-trackbarName");
    auto it_window = args.find("-windowName");

    if (it_trackbar == args.end() || it_window == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-trackbarName val -windowName val?");
        return TCL_ERROR;
    }

    const char* trackbar = Tcl_GetString(it_trackbar->second);
    const char* window = Tcl_GetString(it_window->second);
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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_callback = args.find("-callbackProc");

    if (it_window == args.end() || it_callback == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -callbackProc val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    Tcl_Obj* callback = it_callback->second;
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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_mat = args.find("-mat");

    if (it_window == args.end() || it_mat == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -mat val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    auto mat = get_mat(Tcl_GetString(it_mat->second));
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
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;

    auto it_window = args.find("-windowName");
    auto it_mat = args.find("-mat");

    if (it_window == args.end() || it_mat == args.end()) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-windowName val -mat val?");
        return TCL_ERROR;
    }

    const char* window = Tcl_GetString(it_window->second);
    auto mat = get_mat(Tcl_GetString(it_mat->second));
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
    Tcl_CreateObjCommand(interp, "opencv::highgui::imshow", Imshow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::waitKey", WaitKey_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::destroyAllWindows", DestroyAllWindows_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::destroyWindow", DestroyWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::moveWindow", MoveWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::resizeWindow", ResizeWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::setWindowTitle", SetWindowTitle_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::namedWindow", NamedWindow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::setWindowProperty", SetWindowProperty_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::getWindowProperty", GetWindowProperty_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::createTrackbar", CreateTrackbar_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::setTrackbarPos", SetTrackbarPos_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::getTrackbarPos", GetTrackbarPos_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::setMouseCallback", SetMouseCallback_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::selectROI", SelectROI_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::highgui::selectROIs", SelectROIs_Cmd, nullptr, nullptr);
} 