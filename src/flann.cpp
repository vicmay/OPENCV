#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/flann.hpp>
#include <unordered_map>
#include <string>

// Simple handle management for FLANN index objects
static std::unordered_map<std::string, cv::Ptr<cv::flann::Index>> flann_handles;
static int flann_counter = 0;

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

// opencv::flannCreateIndex dataset
TCL_CMD_IMPL(OpencvFlannCreateIndex) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    if (args.find("dataset") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing -dataset argument"), TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat dataset = MatWrapper::GetMatFromObj(interp, args["dataset"]);
    if (dataset.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid dataset matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = "flann_" + std::to_string(++flann_counter);
    flann_handles[handle] = cv::makePtr<cv::flann::Index>(dataset, cv::flann::KDTreeIndexParams());
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::flannKnnSearch flann_handle query k
TCL_CMD_IMPL(OpencvFlannKnnSearch) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    if (args.find("flann_handle") == args.end() || args.find("query") == args.end() || args.find("k") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing required arguments for opencv::flannKnnSearch"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(args["flann_handle"]);
    auto it = flann_handles.find(handle);
    if (it == flann_handles.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid FLANN handle"), TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat query = MatWrapper::GetMatFromObj(interp, args["query"]);
    if (query.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid query matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    int k;
    if (Tcl_GetIntFromObj(interp, args["k"], &k) != TCL_OK) {
        return TCL_ERROR;
    }
    cv::Mat indices, dists;
    it->second->knnSearch(query, indices, dists, k);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    // Return indices and dists as two lists
    Tcl_Obj* indicesList = Tcl_NewListObj(0, nullptr);
    Tcl_Obj* distsList = Tcl_NewListObj(0, nullptr);
    for (int i = 0; i < indices.rows; ++i) {
        Tcl_Obj* rowIdx = Tcl_NewListObj(0, nullptr);
        Tcl_Obj* rowDist = Tcl_NewListObj(0, nullptr);
        for (int j = 0; j < indices.cols; ++j) {
            Tcl_ListObjAppendElement(interp, rowIdx, Tcl_NewIntObj(indices.at<int>(i, j)));
            Tcl_ListObjAppendElement(interp, rowDist, Tcl_NewDoubleObj(dists.at<float>(i, j)));
        }
        Tcl_ListObjAppendElement(interp, indicesList, rowIdx);
        Tcl_ListObjAppendElement(interp, distsList, rowDist);
    }
    Tcl_ListObjAppendElement(interp, result, indicesList);
    Tcl_ListObjAppendElement(interp, result, distsList);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::flannRadiusSearch flann_handle query radius maxResults
TCL_CMD_IMPL(OpencvFlannRadiusSearch) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    if (args.find("flann_handle") == args.end() || args.find("query") == args.end() || args.find("radius") == args.end() || args.find("maxResults") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing required arguments for opencv::flannRadiusSearch"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(args["flann_handle"]);
    auto it = flann_handles.find(handle);
    if (it == flann_handles.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid FLANN handle"), TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat query = MatWrapper::GetMatFromObj(interp, args["query"]);
    if (query.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid query matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    double radius; int maxResults;
    if (Tcl_GetDoubleFromObj(interp, args["radius"], &radius) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["maxResults"], &maxResults) != TCL_OK) return TCL_ERROR;
    cv::Mat indices, dists;
    it->second->radiusSearch(query, indices, dists, radius, maxResults);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_Obj* indicesList = Tcl_NewListObj(0, nullptr);
    Tcl_Obj* distsList = Tcl_NewListObj(0, nullptr);
    for (int i = 0; i < indices.rows; ++i) {
        Tcl_Obj* rowIdx = Tcl_NewListObj(0, nullptr);
        Tcl_Obj* rowDist = Tcl_NewListObj(0, nullptr);
        for (int j = 0; j < indices.cols; ++j) {
            Tcl_ListObjAppendElement(interp, rowIdx, Tcl_NewIntObj(indices.at<int>(i, j)));
            Tcl_ListObjAppendElement(interp, rowDist, Tcl_NewDoubleObj(dists.at<float>(i, j)));
        }
        Tcl_ListObjAppendElement(interp, indicesList, rowIdx);
        Tcl_ListObjAppendElement(interp, distsList, rowDist);
    }
    Tcl_ListObjAppendElement(interp, result, indicesList);
    Tcl_ListObjAppendElement(interp, result, distsList);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::flannSaveIndex flann_handle filename
TCL_CMD_IMPL(OpencvFlannSaveIndex) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    if (args.find("flann_handle") == args.end() || args.find("filename") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing required arguments for opencv::flannSaveIndex"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(args["flann_handle"]);
    auto it = flann_handles.find(handle);
    if (it == flann_handles.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid FLANN handle"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* filename = Tcl_GetString(args["filename"]);
    it->second->save(filename);
    return TCL_OK;
}
// opencv::flannLoadIndex filename dataset
TCL_CMD_IMPL(OpencvFlannLoadIndex) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    if (args.find("filename") == args.end() || args.find("dataset") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing required arguments for opencv::flannLoadIndex"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* filename = Tcl_GetString(args["filename"]);
    cv::Mat dataset = MatWrapper::GetMatFromObj(interp, args["dataset"]);
    if (dataset.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid dataset matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = "flann_" + std::to_string(++flann_counter);
    flann_handles[handle] = cv::makePtr<cv::flann::Index>(dataset, cv::flann::SavedIndexParams(filename));
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::flannReleaseIndex flann_handle
TCL_CMD_IMPL(OpencvFlannReleaseIndex) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    if (args.find("flann_handle") == args.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Missing required argument for opencv::flannReleaseIndex"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(args["flann_handle"]);
    flann_handles.erase(handle);
    return TCL_OK;
}

// Registration function for flann commands
void RegisterFlannCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::flann::createIndex", OpencvFlannCreateIndex_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::flann::knnSearch", OpencvFlannKnnSearch_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::flann::radiusSearch", OpencvFlannRadiusSearch_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::flann::saveIndex", OpencvFlannSaveIndex_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::flann::loadIndex", OpencvFlannLoadIndex_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::flann::releaseIndex", OpencvFlannReleaseIndex_Cmd, nullptr, nullptr);
} 