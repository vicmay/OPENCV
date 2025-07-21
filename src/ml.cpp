#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/ml.hpp>
#include <unordered_map>
#include <string>

// Simple handle management for SVM objects
static std::unordered_map<std::string, cv::Ptr<cv::ml::SVM>> svm_handles;
static int svm_counter = 0;

// opencv::mlSVMCreate
TCL_CMD_IMPL(OpencvMlSVMCreate) {
    std::string handle = "svm_" + std::to_string(++svm_counter);
    svm_handles[handle] = cv::ml::SVM::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::mlSVMTrainAuto svm_handle samples responses
TCL_CMD_IMPL(OpencvMlSVMTrainAuto) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle samples responses");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid SVM handle"), TCL_STATIC);
        return TCL_ERROR;
    }
    // For simplicity, expect samples and responses as matrix handles
    cv::Mat samples = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat responses = MatWrapper::GetMatFromObj(interp, objv[3]);
    if (samples.empty() || responses.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid samples or responses matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    bool ok = it->second->trainAuto(samples, cv::ml::ROW_SAMPLE, responses);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// Registration function for ml commands
void RegisterMlCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::mlSVMCreate", OpencvMlSVMCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::mlSVMTrainAuto", OpencvMlSVMTrainAuto_Cmd, nullptr, nullptr);
} 