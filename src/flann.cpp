#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/flann.hpp>
#include <unordered_map>
#include <string>

// Simple handle management for FLANN index objects
static std::unordered_map<std::string, cv::Ptr<cv::flann::Index>> flann_handles;
static int flann_counter = 0;

// opencv::flannCreateIndex dataset
TCL_CMD_IMPL(OpencvFlannCreateIndex) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "dataset");
        return TCL_ERROR;
    }
    cv::Mat dataset = MatWrapper::GetMatFromObj(interp, objv[1]);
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
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "flann_handle query k");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = flann_handles.find(handle);
    if (it == flann_handles.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid FLANN handle"), TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat query = MatWrapper::GetMatFromObj(interp, objv[2]);
    if (query.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid query matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    int k;
    if (Tcl_GetIntFromObj(interp, objv[3], &k) != TCL_OK) {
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

// Registration function for flann commands
void RegisterFlannCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::flannCreateIndex", OpencvFlannCreateIndex_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::flannKnnSearch", OpencvFlannKnnSearch_Cmd, nullptr, nullptr);
} 