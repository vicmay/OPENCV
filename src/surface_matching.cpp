#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/surface_matching.hpp>
#include <opencv2/surface_matching/ppf_helpers.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::ppf_match_3d;

// Handle management
static std::unordered_map<std::string, Ptr<PPF3DDetector>> ppf3d_handles;
static int ppf3d_counter = 0;
static std::unordered_map<std::string, Ptr<ICP>> icp_handles;
static int icp_counter = 0;
static std::unordered_map<std::string, Pose3DPtr> pose_handles;
static int pose_counter = 0;

// Helper: parse named arguments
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

// TCL: opencv::surfaceMatching::createPPF3DDetector ?-samplingStep val -distanceStep val -numAngles val -numPairs val?
TCL_CMD_IMPL(OpencvSurfaceMatchingCreatePPF3DDetector) {
    std::map<std::string, Tcl_Obj*> args;
    double samplingStep = 0.05, distanceStep = 0.05;
    int numAngles = 30, numPairs = 10000;
    parse_named_args(interp, objc, objv, args);
    if (args.count("-samplingStep")) Tcl_GetDoubleFromObj(interp, args["-samplingStep"], &samplingStep);
    if (args.count("-distanceStep")) Tcl_GetDoubleFromObj(interp, args["-distanceStep"], &distanceStep);
    if (args.count("-numAngles")) Tcl_GetIntFromObj(interp, args["-numAngles"], &numAngles);
    if (args.count("-numPairs")) Tcl_GetIntFromObj(interp, args["-numPairs"], &numPairs);
    auto ptr = PPF3DDetector::create(samplingStep, distanceStep, numAngles, numPairs);
    std::string handle = "ppf3d_" + std::to_string(++ppf3d_counter);
    ppf3d_handles[handle] = ptr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::ppf3dTrainModel -handle val -model mat
TCL_CMD_IMPL(OpencvSurfaceMatchingPPF3DTrainModel) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-model")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = ppf3d_handles.find(handle);
    if (it == ppf3d_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid PPF3DDetector handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat model = MatWrapper::GetMatFromObj(interp, args["-model"]);
    it->second->trainModel(model);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::ppf3dMatch -handle val -scene mat ?-relativeSceneSampleStep val -relativeSceneDistance val -numResults val?
TCL_CMD_IMPL(OpencvSurfaceMatchingPPF3DMatch) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-scene")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = ppf3d_handles.find(handle);
    if (it == ppf3d_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid PPF3DDetector handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat scene = MatWrapper::GetMatFromObj(interp, args["-scene"]);
    double relativeSceneSampleStep = 0.05, relativeSceneDistance = 0.05;
    int numResults = 100;
    if (args.count("-relativeSceneSampleStep")) Tcl_GetDoubleFromObj(interp, args["-relativeSceneSampleStep"], &relativeSceneSampleStep);
    if (args.count("-relativeSceneDistance")) Tcl_GetDoubleFromObj(interp, args["-relativeSceneDistance"], &relativeSceneDistance);
    if (args.count("-numResults")) Tcl_GetIntFromObj(interp, args["-numResults"], &numResults);
    std::vector<Pose3DPtr> results;
    it->second->match(scene, results, relativeSceneSampleStep, relativeSceneDistance, numResults);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pose : results) {
        std::string poseHandle = "pose_" + std::to_string(++pose_counter);
        pose_handles[poseHandle] = pose;
        Tcl_ListObjAppendElement(interp, resultList, Tcl_NewStringObj(poseHandle.c_str(), -1));
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::createICP
TCL_CMD_IMPL(OpencvSurfaceMatchingCreateICP) {
    auto ptr = makePtr<ICP>();
    std::string handle = "icp_" + std::to_string(++icp_counter);
    icp_handles[handle] = ptr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::icpRegisterModelToScene -handle val -model mat -scene mat ?-initPoses list -numIterations val?
TCL_CMD_IMPL(OpencvSurfaceMatchingICPRegisterModelToScene) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-model") || !args.count("-scene")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = icp_handles.find(handle);
    if (it == icp_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid ICP handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat model = MatWrapper::GetMatFromObj(interp, args["-model"]);
    cv::Mat scene = MatWrapper::GetMatFromObj(interp, args["-scene"]);
    std::vector<Pose3DPtr> initPoses;
    if (args.count("-initPoses")) {
        Tcl_Obj* poseList = args["-initPoses"];
        int len = 0; Tcl_ListObjLength(interp, poseList, &len);
        for (int i = 0; i < len; ++i) {
            Tcl_Obj* pObj; Tcl_ListObjIndex(interp, poseList, i, &pObj);
            std::string poseHandle = Tcl_GetString(pObj);
            if (pose_handles.count(poseHandle)) initPoses.push_back(pose_handles[poseHandle]);
        }
    }
    int numIterations = 100;
    if (args.count("-numIterations")) Tcl_GetIntFromObj(interp, args["-numIterations"], &numIterations);
    std::vector<Pose3DPtr> results;
    it->second->registerModelToScene(model, scene, results, initPoses, numIterations);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pose : results) {
        std::string poseHandle = "pose_" + std::to_string(++pose_counter);
        pose_handles[poseHandle] = pose;
        Tcl_ListObjAppendElement(interp, resultList, Tcl_NewStringObj(poseHandle.c_str(), -1));
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::icpSetParameters -handle val -maxIterations int -tolerance double -rejectionScale double -numLevels int -sampleStepPct double -numThreads int
TCL_CMD_IMPL(OpencvSurfaceMatchingICPSetParameters) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = icp_handles.find(handle);
    if (it == icp_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid ICP handle", TCL_STATIC); return TCL_ERROR; }
    int maxIterations = 100, numLevels = 1, numThreads = 1;
    double tolerance = 0.005, rejectionScale = 2.5, sampleStepPct = 0.25;
    if (args.count("-maxIterations")) Tcl_GetIntFromObj(interp, args["-maxIterations"], &maxIterations);
    if (args.count("-tolerance")) Tcl_GetDoubleFromObj(interp, args["-tolerance"], &tolerance);
    if (args.count("-rejectionScale")) Tcl_GetDoubleFromObj(interp, args["-rejectionScale"], &rejectionScale);
    if (args.count("-numLevels")) Tcl_GetIntFromObj(interp, args["-numLevels"], &numLevels);
    if (args.count("-sampleStepPct")) Tcl_GetDoubleFromObj(interp, args["-sampleStepPct"], &sampleStepPct);
    if (args.count("-numThreads")) Tcl_GetIntFromObj(interp, args["-numThreads"], &numThreads);
    it->second->setICPParameters(maxIterations, tolerance, rejectionScale, numLevels, sampleStepPct, numThreads);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::icpGetParameters -handle val
TCL_CMD_IMPL(OpencvSurfaceMatchingICPGetParameters) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = icp_handles.find(handle);
    if (it == icp_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid ICP handle", TCL_STATIC); return TCL_ERROR; }
    int maxIterations, numLevels, numThreads;
    double tolerance, rejectionScale, sampleStepPct;
    it->second->getICPParameters(maxIterations, tolerance, rejectionScale, numLevels, sampleStepPct, numThreads);
    Tcl_Obj* dict = Tcl_NewDictObj();
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("maxIterations", -1), Tcl_NewIntObj(maxIterations));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("tolerance", -1), Tcl_NewDoubleObj(tolerance));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("rejectionScale", -1), Tcl_NewDoubleObj(rejectionScale));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("numLevels", -1), Tcl_NewIntObj(numLevels));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("sampleStepPct", -1), Tcl_NewDoubleObj(sampleStepPct));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("numThreads", -1), Tcl_NewIntObj(numThreads));
    Tcl_SetObjResult(interp, dict);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::loadPLYSimple -filename val ?-withNormals bool?
TCL_CMD_IMPL(OpencvSurfaceMatchingLoadPLYSimple) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) { Tcl_SetResult(interp, (char*)"Missing -filename", TCL_STATIC); return TCL_ERROR; }
    std::string filename = Tcl_GetString(args["-filename"]);
    bool withNormals = true;
    if (args.count("-withNormals")) {
        int b; Tcl_GetBooleanFromObj(interp, args["-withNormals"], &b); withNormals = b;
    }
    cv::Mat xyz, normals;
    loadPLYSimple(filename.c_str(), xyz, normals, withNormals);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, xyz));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, normals));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::writePLY -filename val -xyz mat -normals mat
TCL_CMD_IMPL(OpencvSurfaceMatchingWritePLY) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename") || !args.count("-xyz") || !args.count("-normals")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string filename = Tcl_GetString(args["-filename"]);
    cv::Mat xyz = MatWrapper::GetMatFromObj(interp, args["-xyz"]);
    cv::Mat normals = MatWrapper::GetMatFromObj(interp, args["-normals"]);
    writePLY(filename.c_str(), xyz, normals);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::poseGetPoseMatrix -handle val
TCL_CMD_IMPL(OpencvSurfaceMatchingPoseGetPoseMatrix) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = pose_handles.find(handle);
    if (it == pose_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid Pose3DPtr handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, it->second->pose));
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::poseGetTranslation -handle val
TCL_CMD_IMPL(OpencvSurfaceMatchingPoseGetTranslation) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = pose_handles.find(handle);
    if (it == pose_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid Pose3DPtr handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_Obj* list = Tcl_NewListObj(0, nullptr);
    for (int i = 0; i < 3; ++i) Tcl_ListObjAppendElement(interp, list, Tcl_NewDoubleObj(it->second->t[i]));
    Tcl_SetObjResult(interp, list);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::poseGetRotation -handle val
TCL_CMD_IMPL(OpencvSurfaceMatchingPoseGetRotation) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = pose_handles.find(handle);
    if (it == pose_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid Pose3DPtr handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_Obj* list = Tcl_NewListObj(0, nullptr);
    for (int i = 0; i < 3; ++i) Tcl_ListObjAppendElement(interp, list, Tcl_NewDoubleObj(it->second->r[i]));
    Tcl_SetObjResult(interp, list);
    return TCL_OK;
}
// Registration function
extern "C" DLLEXPORT void RegisterSurfaceMatchingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::createPPF3DDetector", OpencvSurfaceMatchingCreatePPF3DDetector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::ppf3dTrainModel", OpencvSurfaceMatchingPPF3DTrainModel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::ppf3dMatch", OpencvSurfaceMatchingPPF3DMatch_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::createICP", OpencvSurfaceMatchingCreateICP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::icpRegisterModelToScene", OpencvSurfaceMatchingICPRegisterModelToScene_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::icpSetParameters", OpencvSurfaceMatchingICPSetParameters_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::icpGetParameters", OpencvSurfaceMatchingICPGetParameters_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::loadPLYSimple", OpencvSurfaceMatchingLoadPLYSimple_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::writePLY", OpencvSurfaceMatchingWritePLY_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::poseGetPoseMatrix", OpencvSurfaceMatchingPoseGetPoseMatrix_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::poseGetTranslation", OpencvSurfaceMatchingPoseGetTranslation_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::poseGetRotation", OpencvSurfaceMatchingPoseGetRotation_Cmd, nullptr, nullptr);
} 