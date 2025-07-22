#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/tracking.hpp>
#include <opencv2/video/tracking.hpp>
#include <opencv2/video/background_segm.hpp>
#include <unordered_map>
#include <string>

using namespace cv;
using namespace cv::tracking;

// Handle management for trackers
static std::unordered_map<std::string, Ptr<Tracker>> tracker_handles;
static std::unordered_map<std::string, Ptr<KalmanFilter>> kalman_handles;
static std::unordered_map<std::string, Ptr<BackgroundSubtractor>> bgsub_handles;
static int tracker_counter = 0, kalman_counter = 0, bgsub_counter = 0;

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

// Tracker creation commands (KCF, MIL, TLD, MedianFlow, Boosting, MOSSE, CSRT)
TCL_CMD_IMPL(OpencvTrackingCreateKCF) {
    auto tracker = TrackerKCF::create();
    std::string handle = "tracker_kcf_" + std::to_string(++tracker_counter);
    tracker_handles[handle] = tracker;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTrackingCreateMIL) {
    auto tracker = TrackerMIL::create();
    std::string handle = "tracker_mil_" + std::to_string(++tracker_counter);
    tracker_handles[handle] = tracker;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTrackingCreateTLD) {
    auto tracker = TrackerTLD::create();
    std::string handle = "tracker_tld_" + std::to_string(++tracker_counter);
    tracker_handles[handle] = tracker;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTrackingCreateMedianFlow) {
    auto tracker = TrackerMedianFlow::create();
    std::string handle = "tracker_medianflow_" + std::to_string(++tracker_counter);
    tracker_handles[handle] = tracker;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTrackingCreateBoosting) {
    auto tracker = TrackerBoosting::create();
    std::string handle = "tracker_boosting_" + std::to_string(++tracker_counter);
    tracker_handles[handle] = tracker;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTrackingCreateMOSSE) {
    auto tracker = TrackerMOSSE::create();
    std::string handle = "tracker_mosse_" + std::to_string(++tracker_counter);
    tracker_handles[handle] = tracker;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTrackingCreateCSRT) {
    auto tracker = TrackerCSRT::create();
    std::string handle = "tracker_csrt_" + std::to_string(++tracker_counter);
    tracker_handles[handle] = tracker;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// Kalman filter creation
TCL_CMD_IMPL(OpencvTrackingCreateKalman) {
    auto kalman = std::make_shared<KalmanFilter>();
    std::string handle = "kalman_" + std::to_string(++kalman_counter);
    kalman_handles[handle] = kalman;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// Background subtractor creation
TCL_CMD_IMPL(OpencvTrackingCreateMOG2) {
    auto bg = createBackgroundSubtractorMOG2();
    std::string handle = "bgsub_mog2_" + std::to_string(++bgsub_counter);
    bgsub_handles[handle] = bg;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTrackingCreateMOG) {
    auto bg = createBackgroundSubtractorMOG();
    std::string handle = "bgsub_mog_" + std::to_string(++bgsub_counter);
    bgsub_handles[handle] = bg;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// Registration function for tracking commands
extern "C" DLLEXPORT void RegisterTrackingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::tracking::createKCF", OpencvTrackingCreateKCF_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createMIL", OpencvTrackingCreateMIL_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createTLD", OpencvTrackingCreateTLD_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createMedianFlow", OpencvTrackingCreateMedianFlow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createBoosting", OpencvTrackingCreateBoosting_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createMOSSE", OpencvTrackingCreateMOSSE_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createCSRT", OpencvTrackingCreateCSRT_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createKalman", OpencvTrackingCreateKalman_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createMOG2", OpencvTrackingCreateMOG2_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createMOG", OpencvTrackingCreateMOG_Cmd, nullptr, nullptr);
    // TODO: Register optical flow, motion analysis, and all tracker methods (init, update, etc.)
} 