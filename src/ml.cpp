#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/ml.hpp>
#include <unordered_map>
#include <string>

// Simple handle management for SVM objects
static std::unordered_map<std::string, cv::Ptr<cv::ml::SVM>> svm_handles;
static int svm_counter = 0;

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

// SVM predict, set/get params, save/load
TCL_CMD_IMPL(OpencvMlSVMPredict) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle sample");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SVM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat sample = MatWrapper::GetMatFromObj(interp, objv[2]);
    float result = it->second->predict(sample);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlSVMSetType) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle type");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SVM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int type; Tcl_GetIntFromObj(interp, objv[2], &type);
    it->second->setType(type);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlSVMSetKernel) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle kernelType");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SVM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int kernel; Tcl_GetIntFromObj(interp, objv[2], &kernel);
    it->second->setKernel(kernel);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlSVMSetC) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle C");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SVM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double C; Tcl_GetDoubleFromObj(interp, objv[2], &C);
    it->second->setC(C);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlSVMSetGamma) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle gamma");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SVM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double gamma; Tcl_GetDoubleFromObj(interp, objv[2], &gamma);
    it->second->setGamma(gamma);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlSVMSave) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle filename");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SVM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    const char* filename = Tcl_GetString(objv[2]);
    it->second->save(filename);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlSVMLoad) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "svm_handle filename");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = svm_handles.find(handle);
    if (it == svm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SVM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    const char* filename = Tcl_GetString(objv[2]);
    it->second = cv::Algorithm::load<cv::ml::SVM>(filename);
    return TCL_OK;
}
// KNearest
static std::unordered_map<std::string, cv::Ptr<cv::ml::KNearest>> knn_handles;
static int knn_counter = 0;
TCL_CMD_IMPL(OpencvMlKNearestCreate) {
    std::string handle = "knn_" + std::to_string(++knn_counter);
    knn_handles[handle] = cv::ml::KNearest::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlKNearestTrain) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "knn_handle samples responses");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = knn_handles.find(handle);
    if (it == knn_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid KNearest handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat samples = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat responses = MatWrapper::GetMatFromObj(interp, objv[3]);
    bool ok = it->second->train(samples, cv::ml::ROW_SAMPLE, responses);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlKNearestPredict) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "knn_handle sample");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = knn_handles.find(handle);
    if (it == knn_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid KNearest handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat sample = MatWrapper::GetMatFromObj(interp, objv[2]);
    float result = it->second->predict(sample);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
// RTrees
static std::unordered_map<std::string, cv::Ptr<cv::ml::RTrees>> rtrees_handles;
static int rtrees_counter = 0;
TCL_CMD_IMPL(OpencvMlRTreesCreate) {
    std::string handle = "rtrees_" + std::to_string(++rtrees_counter);
    rtrees_handles[handle] = cv::ml::RTrees::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlRTreesTrain) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "rtrees_handle samples responses");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = rtrees_handles.find(handle);
    if (it == rtrees_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid RTrees handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat samples = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat responses = MatWrapper::GetMatFromObj(interp, objv[3]);
    bool ok = it->second->train(samples, cv::ml::ROW_SAMPLE, responses);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlRTreesPredict) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "rtrees_handle sample");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = rtrees_handles.find(handle);
    if (it == rtrees_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid RTrees handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat sample = MatWrapper::GetMatFromObj(interp, objv[2]);
    float result = it->second->predict(sample);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
// ANN_MLP
static std::unordered_map<std::string, cv::Ptr<cv::ml::ANN_MLP>> annmlp_handles;
static int annmlp_counter = 0;
TCL_CMD_IMPL(OpencvMlANNMLPCreate) {
    std::string handle = "annmlp_" + std::to_string(++annmlp_counter);
    annmlp_handles[handle] = cv::ml::ANN_MLP::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlANNMLPTrain) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "annmlp_handle samples responses");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = annmlp_handles.find(handle);
    if (it == annmlp_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid ANN_MLP handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat samples = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat responses = MatWrapper::GetMatFromObj(interp, objv[3]);
    bool ok = it->second->train(samples, cv::ml::ROW_SAMPLE, responses);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMlANNMLPPredict) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "annmlp_handle sample");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = annmlp_handles.find(handle);
    if (it == annmlp_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid ANN_MLP handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat sample = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat result;
    it->second->predict(sample, result);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, result));
    return TCL_OK;
}
// Registration function for ml commands
void RegisterMlCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::ml::svmCreate", OpencvMlSVMCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmTrainAuto", OpencvMlSVMTrainAuto_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmPredict", OpencvMlSVMPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmSetType", OpencvMlSVMSetType_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmSetKernel", OpencvMlSVMSetKernel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmSetC", OpencvMlSVMSetC_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmSetGamma", OpencvMlSVMSetGamma_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmSave", OpencvMlSVMSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::svmLoad", OpencvMlSVMLoad_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::kNearestCreate", OpencvMlKNearestCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::kNearestTrain", OpencvMlKNearestTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::kNearestPredict", OpencvMlKNearestPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::rTreesCreate", OpencvMlRTreesCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::rTreesTrain", OpencvMlRTreesTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::rTreesPredict", OpencvMlRTreesPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::annMLPCreate", OpencvMlANNMLPCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::annMLPTrain", OpencvMlANNMLPTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ml::annMLPPredict", OpencvMlANNMLPPredict_Cmd, nullptr, nullptr);
} 