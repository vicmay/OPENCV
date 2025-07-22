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
// Tracker: init
TCL_CMD_IMPL(OpencvTrackingTrackerInit) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image") || !args.count("-rect")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image -rect", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = tracker_handles.find(handle);
    if (it == tracker_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid tracker handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    Tcl_Obj* rectList = args["-rect"];
    int len;
    Tcl_ListObjLength(interp, rectList, &len);
    if (len != 4) {
        Tcl_SetResult(interp, (char*)"-rect must be a list of 4 integers (x y w h)", TCL_STATIC);
        return TCL_ERROR;
    }
    int x, y, w, h;
    Tcl_Obj* obj;
    Tcl_ListObjIndex(interp, rectList, 0, &obj); Tcl_GetIntFromObj(interp, obj, &x);
    Tcl_ListObjIndex(interp, rectList, 1, &obj); Tcl_GetIntFromObj(interp, obj, &y);
    Tcl_ListObjIndex(interp, rectList, 2, &obj); Tcl_GetIntFromObj(interp, obj, &w);
    Tcl_ListObjIndex(interp, rectList, 3, &obj); Tcl_GetIntFromObj(interp, obj, &h);
    cv::Rect2d rect(x, y, w, h);
    bool ok = it->second->init(image, rect);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(ok ? 1 : 0));
    return TCL_OK;
}
// Tracker: update
TCL_CMD_IMPL(OpencvTrackingTrackerUpdate) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = tracker_handles.find(handle);
    if (it == tracker_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid tracker handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    cv::Rect2d rect;
    bool ok = it->second->update(image, rect);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(rect.x));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(rect.y));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(rect.width));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(rect.height));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(ok ? 1 : 0));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Kalman: init
TCL_CMD_IMPL(OpencvTrackingKalmanInit) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-dynamParams") || !args.count("-measureParams")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -dynamParams -measureParams", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = kalman_handles.find(handle);
    if (it == kalman_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid Kalman handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int dynamParams, measureParams, controlParams = 0, type = CV_32F;
    Tcl_GetIntFromObj(interp, args["-dynamParams"], &dynamParams);
    Tcl_GetIntFromObj(interp, args["-measureParams"], &measureParams);
    if (args.count("-controlParams")) Tcl_GetIntFromObj(interp, args["-controlParams"], &controlParams);
    if (args.count("-type")) Tcl_GetIntFromObj(interp, args["-type"], &type);
    it->second->init(dynamParams, measureParams, controlParams, type);
    return TCL_OK;
}
// Kalman: predict
TCL_CMD_IMPL(OpencvTrackingKalmanPredict) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = kalman_handles.find(handle);
    if (it == kalman_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid Kalman handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat control;
    if (args.count("-control")) control = MatWrapper::GetMatFromObj(interp, args["-control"]);
    const cv::Mat& pred = it->second->predict(control);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, pred));
    return TCL_OK;
}
// Kalman: correct
TCL_CMD_IMPL(OpencvTrackingKalmanCorrect) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-measurement")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -measurement", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = kalman_handles.find(handle);
    if (it == kalman_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid Kalman handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat measurement = MatWrapper::GetMatFromObj(interp, args["-measurement"]);
    const cv::Mat& corr = it->second->correct(measurement);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, corr));
    return TCL_OK;
}
// BackgroundSubtractor: apply
TCL_CMD_IMPL(OpencvTrackingBGSubApply) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = bgsub_handles.find(handle);
    if (it == bgsub_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid BGSub handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    cv::Mat fgmask;
    it->second->apply(image, fgmask);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, fgmask));
    return TCL_OK;
}
// BackgroundSubtractor: getBackgroundImage
TCL_CMD_IMPL(OpencvTrackingBGSubGetBackgroundImage) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = bgsub_handles.find(handle);
    if (it == bgsub_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid BGSub handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat bg;
    it->second->getBackgroundImage(bg);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, bg));
    return TCL_OK;
}
// Optical Flow: calcOpticalFlowPyrLK
TCL_CMD_IMPL(OpencvTrackingCalcOpticalFlowPyrLK) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-prevImg") || !args.count("-nextImg") || !args.count("-prevPts")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -prevImg -nextImg -prevPts", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat prevImg = MatWrapper::GetMatFromObj(interp, args["-prevImg"]);
    cv::Mat nextImg = MatWrapper::GetMatFromObj(interp, args["-nextImg"]);
    std::vector<cv::Point2f> prevPts = MatWrapper::GetPoint2fVecFromObj(interp, args["-prevPts"]);
    std::vector<cv::Point2f> nextPts;
    std::vector<uchar> status;
    std::vector<float> err;
    calcOpticalFlowPyrLK(prevImg, nextImg, prevPts, nextPts, status, err);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : nextPts) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
        Tcl_ListObjAppendElement(interp, result, ptList);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Optical Flow: calcOpticalFlowFarneback
TCL_CMD_IMPL(OpencvTrackingCalcOpticalFlowFarneback) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-prevImg") || !args.count("-nextImg")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -prevImg -nextImg", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat prevImg = MatWrapper::GetMatFromObj(interp, args["-prevImg"]);
    cv::Mat nextImg = MatWrapper::GetMatFromObj(interp, args["-nextImg"]);
    cv::Mat flow;
    calcOpticalFlowFarneback(prevImg, nextImg, flow, 0.5, 3, 15, 3, 5, 1.2, 0);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(flow));
    return TCL_OK;
}
// Optical Flow: buildOpticalFlowPyramid
TCL_CMD_IMPL(OpencvTrackingBuildOpticalFlowPyramid) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-img")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -img", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-img"]);
    std::vector<cv::Mat> pyramid;
    buildOpticalFlowPyramid(img, pyramid, cv::Size(21, 21), 3);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& mat : pyramid) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::NewObjFromMat(mat));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Optical Flow: createOptFlow_DualTVL1
TCL_CMD_IMPL(OpencvTrackingCreateOptFlowDualTVL1) {
    auto tvl1 = cv::optflow::createOptFlow_DualTVL1();
    std::string handle = "tvl1_" + std::to_string(rand());
    // You may want to add a handle map for TVL1 if you need to keep it around
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// Motion Analysis: estimateRigidTransform
TCL_CMD_IMPL(OpencvTrackingEstimateRigidTransform) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-dst")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -src -dst", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    cv::Mat dst = MatWrapper::GetMatFromObj(interp, args["-dst"]);
    cv::Mat trans = estimateRigidTransform(src, dst, false);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(trans));
    return TCL_OK;
}
// Motion Analysis: findTransformECC
TCL_CMD_IMPL(OpencvTrackingFindTransformECC) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-templateImg") || !args.count("-inputImg")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -templateImg -inputImg", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat templateImg = MatWrapper::GetMatFromObj(interp, args["-templateImg"]);
    cv::Mat inputImg = MatWrapper::GetMatFromObj(interp, args["-inputImg"]);
    cv::Mat warpMat = cv::Mat::eye(2, 3, CV_32F);
    double cc = findTransformECC(templateImg, inputImg, warpMat);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(cc));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::NewObjFromMat(warpMat));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Motion Analysis: CamShift
TCL_CMD_IMPL(OpencvTrackingCamShift) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-probImage") || !args.count("-window")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -probImage -window", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat probImage = MatWrapper::GetMatFromObj(interp, args["-probImage"]);
    cv::Rect window = MatWrapper::GetRectFromObj(interp, args["-window"]);
    cv::RotatedRect box = CamShift(probImage, window, cv::TermCriteria(cv::TermCriteria::EPS | cv::TermCriteria::COUNT, 10, 1));
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(box.center.x));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(box.center.y));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(box.size.width));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(box.size.height));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(box.angle));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Motion Analysis: meanShift
TCL_CMD_IMPL(OpencvTrackingMeanShift) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-probImage") || !args.count("-window")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -probImage -window", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat probImage = MatWrapper::GetMatFromObj(interp, args["-probImage"]);
    cv::Rect window = MatWrapper::GetRectFromObj(interp, args["-window"]);
    int term = meanShift(probImage, window, cv::TermCriteria(cv::TermCriteria::EPS | cv::TermCriteria::COUNT, 10, 1));
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(term));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(window.x));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(window.y));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(window.width));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(window.height));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Registration function for tracking commands (add new commands)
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
    Tcl_CreateObjCommand(interp, "opencv::tracking::trackerInit", OpencvTrackingTrackerInit_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::trackerUpdate", OpencvTrackingTrackerUpdate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::kalmanInit", OpencvTrackingKalmanInit_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::kalmanPredict", OpencvTrackingKalmanPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::kalmanCorrect", OpencvTrackingKalmanCorrect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::bgsubApply", OpencvTrackingBGSubApply_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::bgsubGetBackgroundImage", OpencvTrackingBGSubGetBackgroundImage_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::calcOpticalFlowPyrLK", OpencvTrackingCalcOpticalFlowPyrLK_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::calcOpticalFlowFarneback", OpencvTrackingCalcOpticalFlowFarneback_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::buildOpticalFlowPyramid", OpencvTrackingBuildOpticalFlowPyramid_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::createOptFlow_DualTVL1", OpencvTrackingCreateOptFlowDualTVL1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::estimateRigidTransform", OpencvTrackingEstimateRigidTransform_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::findTransformECC", OpencvTrackingFindTransformECC_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::CamShift", OpencvTrackingCamShift_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::tracking::meanShift", OpencvTrackingMeanShift_Cmd, nullptr, nullptr);
    // TODO: Register optical flow, motion analysis, etc.
} 