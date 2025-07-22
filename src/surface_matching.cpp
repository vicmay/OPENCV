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

// TCL: opencv::surfaceMatching::createPPF3DDetector ?-samplingStep val -distanceStep val -numAngles val?
TCL_CMD_IMPL(OpencvSurfaceMatchingCreatePPF3DDetector) {
    std::map<std::string, Tcl_Obj*> args;
    double samplingStep = 0.05, distanceStep = 0.05;
    int numAngles = 30;
    parse_named_args(interp, objc, objv, args);
    if (args.count("-samplingStep")) Tcl_GetDoubleFromObj(interp, args["-samplingStep"], &samplingStep);
    if (args.count("-distanceStep")) Tcl_GetDoubleFromObj(interp, args["-distanceStep"], &distanceStep);
    if (args.count("-numAngles")) Tcl_GetIntFromObj(interp, args["-numAngles"], &numAngles);
    auto ptr = makePtr<PPF3DDetector>(samplingStep, distanceStep, numAngles);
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
// TCL: opencv::surfaceMatching::ppf3dMatch -handle val -scene mat ?-relativeSceneSampleStep val -relativeSceneDistance val?
TCL_CMD_IMPL(OpencvSurfaceMatchingPPF3DMatch) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-scene")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = ppf3d_handles.find(handle);
    if (it == ppf3d_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid PPF3DDetector handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat scene = MatWrapper::GetMatFromObj(interp, args["-scene"]);
    double relativeSceneSampleStep = 1.0/5.0, relativeSceneDistance = 0.03;
    if (args.count("-relativeSceneSampleStep")) Tcl_GetDoubleFromObj(interp, args["-relativeSceneSampleStep"], &relativeSceneSampleStep);
    if (args.count("-relativeSceneDistance")) Tcl_GetDoubleFromObj(interp, args["-relativeSceneDistance"], &relativeSceneDistance);
    std::vector<Pose3DPtr> results;
    it->second->match(scene, results, relativeSceneSampleStep, relativeSceneDistance);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pose : results) {
        std::string poseHandle = "pose_" + std::to_string(++pose_counter);
        pose_handles[poseHandle] = pose;
        Tcl_ListObjAppendElement(interp, resultList, Tcl_NewStringObj(poseHandle.c_str(), -1));
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::ppf3dSetSearchParams -handle val ?-positionThreshold val -rotationThreshold val -useWeightedClustering bool?
TCL_CMD_IMPL(OpencvSurfaceMatchingPPF3DSetSearchParams) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = ppf3d_handles.find(handle);
    if (it == ppf3d_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid PPF3DDetector handle", TCL_STATIC); return TCL_ERROR; }
    double positionThreshold = -1, rotationThreshold = -1;
    int useWeightedClustering = 0;
    if (args.count("-positionThreshold")) Tcl_GetDoubleFromObj(interp, args["-positionThreshold"], &positionThreshold);
    if (args.count("-rotationThreshold")) Tcl_GetDoubleFromObj(interp, args["-rotationThreshold"], &rotationThreshold);
    if (args.count("-useWeightedClustering")) Tcl_GetBooleanFromObj(interp, args["-useWeightedClustering"], &useWeightedClustering);
    it->second->setSearchParams(positionThreshold, rotationThreshold, useWeightedClustering != 0);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::createICP ?-iterations int -tolerance float -rejectionScale float -numLevels int -sampleType int -numMaxCorr int?
TCL_CMD_IMPL(OpencvSurfaceMatchingCreateICP) {
    std::map<std::string, Tcl_Obj*> args;
    int iterations = 250, numLevels = 6, sampleType = 0, numMaxCorr = 1;
    float tolerance = 0.005f, rejectionScale = 2.5f;
    parse_named_args(interp, objc, objv, args);
    if (args.count("-iterations")) Tcl_GetIntFromObj(interp, args["-iterations"], &iterations);
    if (args.count("-tolerance")) Tcl_GetDoubleFromObj(interp, args["-tolerance"], (double*)&tolerance);
    if (args.count("-rejectionScale")) Tcl_GetDoubleFromObj(interp, args["-rejectionScale"], (double*)&rejectionScale);
    if (args.count("-numLevels")) Tcl_GetIntFromObj(interp, args["-numLevels"], &numLevels);
    if (args.count("-sampleType")) Tcl_GetIntFromObj(interp, args["-sampleType"], &sampleType);
    if (args.count("-numMaxCorr")) Tcl_GetIntFromObj(interp, args["-numMaxCorr"], &numMaxCorr);
    auto ptr = makePtr<ICP>(iterations, tolerance, rejectionScale, numLevels, sampleType, numMaxCorr);
    std::string handle = "icp_" + std::to_string(++icp_counter);
    icp_handles[handle] = ptr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::icpRegisterModelToScene -handle val -model mat -scene mat
TCL_CMD_IMPL(OpencvSurfaceMatchingICPRegisterModelToScene) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-model") || !args.count("-scene")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = icp_handles.find(handle);
    if (it == icp_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid ICP handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat model = MatWrapper::GetMatFromObj(interp, args["-model"]);
    cv::Mat scene = MatWrapper::GetMatFromObj(interp, args["-scene"]);
    double residual = 0.0;
    cv::Matx44d pose;
    int ret = it->second->registerModelToScene(model, scene, residual, pose);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(residual));
    // Convert Matx44d to Mat for TCL
    cv::Mat poseMat(4, 4, CV_64F, (void*)pose.val);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, poseMat));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(ret));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::icpRegisterModelToScenePoses -handle val -model mat -scene mat -poses list
TCL_CMD_IMPL(OpencvSurfaceMatchingICPRegisterModelToScenePoses) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-model") || !args.count("-scene") || !args.count("-poses")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = icp_handles.find(handle);
    if (it == icp_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid ICP handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat model = MatWrapper::GetMatFromObj(interp, args["-model"]);
    cv::Mat scene = MatWrapper::GetMatFromObj(interp, args["-scene"]);
    std::vector<Pose3DPtr> poses;
    Tcl_Obj* poseList = args["-poses"];
    int len = 0; Tcl_ListObjLength(interp, poseList, &len);
    for (int i = 0; i < len; ++i) {
        Tcl_Obj* pObj; Tcl_ListObjIndex(interp, poseList, i, &pObj);
        std::string poseHandle = Tcl_GetString(pObj);
        if (pose_handles.count(poseHandle)) poses.push_back(pose_handles[poseHandle]);
    }
    int ret = it->second->registerModelToScene(model, scene, poses);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pose : poses) {
        std::string poseHandle = "pose_" + std::to_string(++pose_counter);
        pose_handles[poseHandle] = pose;
        Tcl_ListObjAppendElement(interp, resultList, Tcl_NewStringObj(poseHandle.c_str(), -1));
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::loadPLYSimple -filename val ?-withNormals bool?
TCL_CMD_IMPL(OpencvSurfaceMatchingLoadPLYSimple) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) { Tcl_SetResult(interp, (char*)"Missing -filename", TCL_STATIC); return TCL_ERROR; }
    std::string filename = Tcl_GetString(args["-filename"]);
    int withNormals = 0;
    if (args.count("-withNormals")) Tcl_GetBooleanFromObj(interp, args["-withNormals"], &withNormals);
    cv::Mat result = loadPLYSimple(filename.c_str(), withNormals);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, result));
    return TCL_OK;
}
// TCL: opencv::surfaceMatching::writePLY -xyz mat -normals mat -filename val
TCL_CMD_IMPL(OpencvSurfaceMatchingWritePLY) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename") || !args.count("-xyz") || !args.count("-normals")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string filename = Tcl_GetString(args["-filename"]);
    cv::Mat xyz = MatWrapper::GetMatFromObj(interp, args["-xyz"]);
    cv::Mat normals = MatWrapper::GetMatFromObj(interp, args["-normals"]);
    writePLY(xyz, normals, filename);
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
    // Convert Matx44d to Mat for TCL
    cv::Mat poseMat(4, 4, CV_64F, (void*)it->second->pose.val);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, poseMat));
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
// TCL: opencv::surfaceMatching::poseGetQuaternion -handle val
TCL_CMD_IMPL(OpencvSurfaceMatchingPoseGetQuaternion) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = pose_handles.find(handle);
    if (it == pose_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid Pose3DPtr handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_Obj* list = Tcl_NewListObj(0, nullptr);
    for (int i = 0; i < 4; ++i) Tcl_ListObjAppendElement(interp, list, Tcl_NewDoubleObj(it->second->q[i]));
    Tcl_SetObjResult(interp, list);
    return TCL_OK;
}
// Registration function
extern "C" DLLEXPORT void RegisterSurfaceMatchingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::createPPF3DDetector", OpencvSurfaceMatchingCreatePPF3DDetector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::ppf3dTrainModel", OpencvSurfaceMatchingPPF3DTrainModel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::ppf3dMatch", OpencvSurfaceMatchingPPF3DMatch_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::ppf3dSetSearchParams", OpencvSurfaceMatchingPPF3DSetSearchParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::createICP", OpencvSurfaceMatchingCreateICP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::icpRegisterModelToScene", OpencvSurfaceMatchingICPRegisterModelToScene_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::icpRegisterModelToScenePoses", OpencvSurfaceMatchingICPRegisterModelToScenePoses_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::loadPLYSimple", OpencvSurfaceMatchingLoadPLYSimple_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::writePLY", OpencvSurfaceMatchingWritePLY_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::poseGetPoseMatrix", OpencvSurfaceMatchingPoseGetPoseMatrix_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::poseGetTranslation", OpencvSurfaceMatchingPoseGetTranslation_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::surfaceMatching::poseGetQuaternion", OpencvSurfaceMatchingPoseGetQuaternion_Cmd, nullptr, nullptr);
} 