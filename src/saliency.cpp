#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/saliency.hpp>
#include <opencv2/saliency/saliencySpecializedClasses.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::saliency;

// Handle management for saliency algorithms
static std::unordered_map<std::string, Ptr<StaticSaliencySpectralResidual>> spectral_handles;
static int spectral_counter = 0;
static std::unordered_map<std::string, Ptr<StaticSaliencyFineGrained>> finegrained_handles;
static int finegrained_counter = 0;
static std::unordered_map<std::string, Ptr<MotionSaliencyBinWangApr2014>> motion_handles;
static int motion_counter = 0;
static std::unordered_map<std::string, Ptr<ObjectnessBING>> objectness_handles;
static int objectness_counter = 0;

// TCL: opencv::saliency::createSpectralResidual
TCL_CMD_IMPL(OpencvSaliencyCreateSpectralResidual) {
    std::string handle = "spectral_" + std::to_string(++spectral_counter);
    spectral_handles[handle] = StaticSaliencySpectralResidual::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::saliency::createFineGrained
TCL_CMD_IMPL(OpencvSaliencyCreateFineGrained) {
    std::string handle = "finegrained_" + std::to_string(++finegrained_counter);
    finegrained_handles[handle] = StaticSaliencyFineGrained::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::saliency::createMotionBinWangApr2014
TCL_CMD_IMPL(OpencvSaliencyCreateMotionBinWangApr2014) {
    std::string handle = "motion_" + std::to_string(++motion_counter);
    motion_handles[handle] = MotionSaliencyBinWangApr2014::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::saliency::createObjectnessBING
TCL_CMD_IMPL(OpencvSaliencyCreateObjectnessBING) {
    std::string handle = "objectness_" + std::to_string(++objectness_counter);
    objectness_handles[handle] = ObjectnessBING::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// Skeleton stub command for saliency
TCL_CMD_IMPL(OpencvSaliencyInfo) {
    Tcl_SetResult(interp, (char*)"saliency module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// TCL: opencv::saliency::spectralResidualComputeSaliency -handle val -input val
TCL_CMD_IMPL(OpencvSaliencySpectralResidualComputeSaliency) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = spectral_handles.find(handle);
    if (it == spectral_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SpectralResidual handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat input = MatWrapper::GetMatFromObj(interp, args["-input"]);
    cv::Mat saliencyMap;
    bool ok = it->second->computeSaliency(input, saliencyMap);
    if (!ok) {
        Tcl_SetResult(interp, (char*)"computeSaliency failed", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(saliencyMap));
    return TCL_OK;
}
// TCL: opencv::saliency::fineGrainedComputeSaliency -handle val -input val
TCL_CMD_IMPL(OpencvSaliencyFineGrainedComputeSaliency) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = finegrained_handles.find(handle);
    if (it == finegrained_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FineGrained handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat input = MatWrapper::GetMatFromObj(interp, args["-input"]);
    cv::Mat saliencyMap;
    bool ok = it->second->computeSaliency(input, saliencyMap);
    if (!ok) {
        Tcl_SetResult(interp, (char*)"computeSaliency failed", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(saliencyMap));
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014ComputeSaliency -handle val -input val
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014ComputeSaliency) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat input = MatWrapper::GetMatFromObj(interp, args["-input"]);
    cv::Mat saliencyMap;
    bool ok = it->second->computeSaliency(input, saliencyMap);
    if (!ok) {
        Tcl_SetResult(interp, (char*)"computeSaliency failed", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(saliencyMap));
    return TCL_OK;
}
// TCL: opencv::saliency::objectnessBINGComputeSaliency -handle val -input val
TCL_CMD_IMPL(OpencvSaliencyObjectnessBINGComputeSaliency) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = objectness_handles.find(handle);
    if (it == objectness_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid ObjectnessBING handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat input = MatWrapper::GetMatFromObj(interp, args["-input"]);
    cv::Mat saliencyMap;
    bool ok = it->second->computeSaliency(input, saliencyMap);
    if (!ok) {
        Tcl_SetResult(interp, (char*)"computeSaliency failed", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(saliencyMap));
    return TCL_OK;
}
// TCL: opencv::saliency::spectralResidualComputeBinaryMap -handle val -saliencyMap val
TCL_CMD_IMPL(OpencvSaliencySpectralResidualComputeBinaryMap) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-saliencyMap")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -saliencyMap", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = spectral_handles.find(handle);
    if (it == spectral_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid SpectralResidual handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat saliencyMap = MatWrapper::GetMatFromObj(interp, args["-saliencyMap"]);
    cv::Mat binaryMap;
    bool ok = it->second->computeBinaryMap(saliencyMap, binaryMap);
    if (!ok) {
        Tcl_SetResult(interp, (char*)"computeBinaryMap failed", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(binaryMap));
    return TCL_OK;
}
// TCL: opencv::saliency::fineGrainedComputeBinaryMap -handle val -saliencyMap val
TCL_CMD_IMPL(OpencvSaliencyFineGrainedComputeBinaryMap) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-saliencyMap")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -saliencyMap", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = finegrained_handles.find(handle);
    if (it == finegrained_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FineGrained handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat saliencyMap = MatWrapper::GetMatFromObj(interp, args["-saliencyMap"]);
    cv::Mat binaryMap;
    bool ok = it->second->computeBinaryMap(saliencyMap, binaryMap);
    if (!ok) {
        Tcl_SetResult(interp, (char*)"computeBinaryMap failed", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(binaryMap));
    return TCL_OK;
}
// TCL: opencv::saliency::objectnessBINGSetTrainingPath -handle val -trainingPath val
TCL_CMD_IMPL(OpencvSaliencyObjectnessBINGSetTrainingPath) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-trainingPath")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -trainingPath", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = objectness_handles.find(handle);
    if (it == objectness_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid ObjectnessBING handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string path = Tcl_GetString(args["-trainingPath"]);
    it->second->setTrainingPath(path);
    return TCL_OK;
}
// TCL: opencv::saliency::objectnessBINGSetBBResDir -handle val -resultsDir val
TCL_CMD_IMPL(OpencvSaliencyObjectnessBINGSetBBResDir) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-resultsDir")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -resultsDir", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = objectness_handles.find(handle);
    if (it == objectness_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid ObjectnessBING handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string dir = Tcl_GetString(args["-resultsDir"]);
    it->second->setBBResDir(dir);
    return TCL_OK;
}
// TCL: opencv::saliency::objectnessBINGGetObjectnessValues -handle val
TCL_CMD_IMPL(OpencvSaliencyObjectnessBINGGetObjectnessValues) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = objectness_handles.find(handle);
    if (it == objectness_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid ObjectnessBING handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat values;
    it->second->getObjectnessValues(values);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(values));
    return TCL_OK;
}

// TCL: opencv::saliency::motionBinWangApr2014SetImagesize -handle val -width int -height int
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetImagesize) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-width") || !args.count("-height")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -width -height", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int width, height;
    Tcl_GetIntFromObj(interp, args["-width"], &width);
    Tcl_GetIntFromObj(interp, args["-height"], &height);
    it->second->setImagesize(width, height);
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014SetTrainingPath -handle val -trainingPath val
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetTrainingPath) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-trainingPath")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -trainingPath", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string path = Tcl_GetString(args["-trainingPath"]);
    it->second->setTrainingPath(path);
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014SetVarThreshold -handle val -value double
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetVarThreshold) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -value", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    it->second->setVarThreshold(value);
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014SetVarSigma -handle val -value double
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetVarSigma) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -value", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    it->second->setVarSigma(value);
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014SetVarAlpha -handle val -value double
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetVarAlpha) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -value", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    it->second->setVarAlpha(value);
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014SetVarBeta -handle val -value double
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetVarBeta) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -value", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    it->second->setVarBeta(value);
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014SetVarMinArea -handle val -value double
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetVarMinArea) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -value", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    it->second->setVarMinArea(value);
    return TCL_OK;
}
// TCL: opencv::saliency::motionBinWangApr2014SetVarMaxArea -handle val -value double
TCL_CMD_IMPL(OpencvSaliencyMotionBinWangApr2014SetVarMaxArea) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -value", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = motion_handles.find(handle);
    if (it == motion_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MotionSaliencyBinWangApr2014 handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    it->second->setVarMaxArea(value);
    return TCL_OK;
}

// Registration function for saliency commands
extern "C" DLLEXPORT void RegisterSaliencyCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::saliency::info", OpencvSaliencyInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createSpectralResidual", OpencvSaliencyCreateSpectralResidual_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createFineGrained", OpencvSaliencyCreateFineGrained_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createMotionBinWangApr2014", OpencvSaliencyCreateMotionBinWangApr2014_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::createObjectnessBING", OpencvSaliencyCreateObjectnessBING_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::spectralResidualComputeSaliency", OpencvSaliencySpectralResidualComputeSaliency_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::fineGrainedComputeSaliency", OpencvSaliencyFineGrainedComputeSaliency_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014ComputeSaliency", OpencvSaliencyMotionBinWangApr2014ComputeSaliency_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::objectnessBINGComputeSaliency", OpencvSaliencyObjectnessBINGComputeSaliency_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::spectralResidualComputeBinaryMap", OpencvSaliencySpectralResidualComputeBinaryMap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::fineGrainedComputeBinaryMap", OpencvSaliencyFineGrainedComputeBinaryMap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::objectnessBINGSetTrainingPath", OpencvSaliencyObjectnessBINGSetTrainingPath_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::objectnessBINGSetBBResDir", OpencvSaliencyObjectnessBINGSetBBResDir_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::objectnessBINGGetObjectnessValues", OpencvSaliencyObjectnessBINGGetObjectnessValues_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetImagesize", OpencvSaliencyMotionBinWangApr2014SetImagesize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetTrainingPath", OpencvSaliencyMotionBinWangApr2014SetTrainingPath_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetVarThreshold", OpencvSaliencyMotionBinWangApr2014SetVarThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetVarSigma", OpencvSaliencyMotionBinWangApr2014SetVarSigma_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetVarAlpha", OpencvSaliencyMotionBinWangApr2014SetVarAlpha_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetVarBeta", OpencvSaliencyMotionBinWangApr2014SetVarBeta_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetVarMinArea", OpencvSaliencyMotionBinWangApr2014SetVarMinArea_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::saliency::motionBinWangApr2014SetVarMaxArea", OpencvSaliencyMotionBinWangApr2014SetVarMaxArea_Cmd, nullptr, nullptr);
} 