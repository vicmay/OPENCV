#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/bgsegm.hpp>
#include <unordered_map>
#include <string>

using namespace cv;
using namespace cv::bgsegm;

// Handle management for background subtractors
static std::unordered_map<std::string, Ptr<BackgroundSubtractor>> bgsegm_handles;
static int bgsegm_counter = 0;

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

// TCL: opencv::bgsegm::createBackgroundSubtractorMOG
TCL_CMD_IMPL(OpencvBgsegmCreateMOG) {
    std::map<std::string, Tcl_Obj*> args;
    int history = 200;
    int nmixtures = 5;
    double backgroundRatio = 0.7;
    double noiseSigma = 0;
    parse_named_args(interp, objc, objv, args);
    if (args.count("-history")) Tcl_GetIntFromObj(interp, args["-history"], &history);
    if (args.count("-nmixtures")) Tcl_GetIntFromObj(interp, args["-nmixtures"], &nmixtures);
    if (args.count("-backgroundRatio")) Tcl_GetDoubleFromObj(interp, args["-backgroundRatio"], &backgroundRatio);
    if (args.count("-noiseSigma")) Tcl_GetDoubleFromObj(interp, args["-noiseSigma"], &noiseSigma);
    std::string handle = "bgsegm_mog_" + std::to_string(++bgsegm_counter);
    bgsegm_handles[handle] = createBackgroundSubtractorMOG(history, nmixtures, backgroundRatio, noiseSigma);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::bgsegm::createBackgroundSubtractorGMG
TCL_CMD_IMPL(OpencvBgsegmCreateGMG) {
    std::string handle = "bgsegm_gmg_" + std::to_string(++bgsegm_counter);
    bgsegm_handles[handle] = createBackgroundSubtractorGMG();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::bgsegm::createBackgroundSubtractorCNT
TCL_CMD_IMPL(OpencvBgsegmCreateCNT) {
    std::string handle = "bgsegm_cnt_" + std::to_string(++bgsegm_counter);
    bgsegm_handles[handle] = createBackgroundSubtractorCNT();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::bgsegm::createBackgroundSubtractorGSOC
TCL_CMD_IMPL(OpencvBgsegmCreateGSOC) {
    std::string handle = "bgsegm_gsoc_" + std::to_string(++bgsegm_counter);
    bgsegm_handles[handle] = createBackgroundSubtractorGSOC();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::bgsegm::createBackgroundSubtractorLSBP
TCL_CMD_IMPL(OpencvBgsegmCreateLSBP) {
    std::string handle = "bgsegm_lsbp_" + std::to_string(++bgsegm_counter);
    bgsegm_handles[handle] = createBackgroundSubtractorLSBP();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::bgsegm::apply -handle val -image val
TCL_CMD_IMPL(OpencvBgsegmApply) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = bgsegm_handles.find(handle);
    if (it == bgsegm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid bgsegm handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    cv::Mat fgmask;
    it->second->apply(image, fgmask);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(fgmask));
    return TCL_OK;
}
// TCL: opencv::bgsegm::getBackgroundImage -handle val
TCL_CMD_IMPL(OpencvBgsegmGetBackgroundImage) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = bgsegm_handles.find(handle);
    if (it == bgsegm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid bgsegm handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat bg;
    it->second->getBackgroundImage(bg);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(bg));
    return TCL_OK;
}
// Add clear method for all subtractors
TCL_CMD_IMPL(OpencvBgsegmClear) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = bgsegm_handles.find(handle);
    if (it == bgsegm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid bgsegm handle", TCL_STATIC);
        return TCL_ERROR;
    }
    it->second->clear();
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}
// Registration function for bgsegm commands
extern "C" DLLEXPORT void RegisterBgsegmCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::createBackgroundSubtractorMOG", OpencvBgsegmCreateMOG_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::createBackgroundSubtractorGMG", OpencvBgsegmCreateGMG_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::createBackgroundSubtractorCNT", OpencvBgsegmCreateCNT_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::createBackgroundSubtractorGSOC", OpencvBgsegmCreateGSOC_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::createBackgroundSubtractorLSBP", OpencvBgsegmCreateLSBP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::apply", OpencvBgsegmApply_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::getBackgroundImage", OpencvBgsegmGetBackgroundImage_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bgsegm::clear", OpencvBgsegmClear_Cmd, nullptr, nullptr);
} 