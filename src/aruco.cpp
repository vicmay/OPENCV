#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/aruco.hpp>
#include <unordered_map>
#include <string>

using namespace cv;
using namespace cv::aruco;

// Handle management for dictionaries, detectors, boards, etc.
static std::unordered_map<std::string, Ptr<Dictionary>> dict_handles;
static std::unordered_map<std::string, Ptr<GridBoard>> board_handles;
static int dict_counter = 0, board_counter = 0;

// TCL: opencv::aruco::getPredefinedDictionary -dictId val
TCL_CMD_IMPL(OpencvArucoGetPredefinedDictionary) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-dictId")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -dictId", TCL_STATIC);
        return TCL_ERROR;
    }
    int dictId;
    if (Tcl_GetIntFromObj(interp, args["-dictId"], &dictId) != TCL_OK) return TCL_ERROR;
    auto dict = getPredefinedDictionary(dictId);
    std::string handle = "dict_" + std::to_string(++dict_counter);
    dict_handles[handle] = dict;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::aruco::drawMarker -dictHandle val -id val -sidePixels val -out val
TCL_CMD_IMPL(OpencvArucoDrawMarker) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-dictHandle") || !args.count("-id") || !args.count("-sidePixels") || !args.count("-out")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -dictHandle -id -sidePixels -out", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string dictHandle = Tcl_GetString(args["-dictHandle"]);
    auto it = dict_handles.find(dictHandle);
    if (it == dict_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid dictionary handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int id, sidePixels;
    if (Tcl_GetIntFromObj(interp, args["-id"], &id) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-sidePixels"], &sidePixels) != TCL_OK) return TCL_ERROR;
    cv::Mat markerImg;
    drawMarker(it->second, id, sidePixels, markerImg);
    // Store or return markerImg as needed (stub: just return success)
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}
// TCL: opencv::aruco::detectMarkers -image val -dictHandle val
TCL_CMD_IMPL(OpencvArucoDetectMarkers) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-dictHandle")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -image -dictHandle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string dictHandle = Tcl_GetString(args["-dictHandle"]);
    auto it = dict_handles.find(dictHandle);
    if (it == dict_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid dictionary handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::vector<std::vector<cv::Point2f>> corners;
    std::vector<int> ids;
    detectMarkers(image, it->second, corners, ids);
    // Return ids as a Tcl list
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (int id : ids) {
        Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(id));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::aruco::drawDetectedMarkers -image val -corners val -ids val
TCL_CMD_IMPL(OpencvArucoDrawDetectedMarkers) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-corners")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -image -corners", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    // corners and ids parsing omitted for brevity (stub)
    // drawDetectedMarkers(image, corners, ids);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}
// TCL: opencv::aruco::estimatePoseSingleMarkers -corners val -markerLength val -cameraMatrix val -distCoeffs val
TCL_CMD_IMPL(OpencvArucoEstimatePoseSingleMarkers) {
    // Stub: just return success
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}
// TCL: opencv::aruco::estimatePoseBoard -corners val -ids val -boardHandle val -cameraMatrix val -distCoeffs val
TCL_CMD_IMPL(OpencvArucoEstimatePoseBoard) {
    // Stub: just return success
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}
// TCL: opencv::aruco::refineDetectedMarkers -image val -boardHandle val -corners val -ids val -rejected val -cameraMatrix val -distCoeffs val
TCL_CMD_IMPL(OpencvArucoRefineDetectedMarkers) {
    // Stub: just return success
    Tcl_SetObjResult(interp, Tcl_NewIntObj(1));
    return TCL_OK;
}
// TCL: opencv::aruco::createGridBoard -markersX val -markersY val -markerLength val -markerSeparation val -dictHandle val
TCL_CMD_IMPL(OpencvArucoCreateGridBoard) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-markersX") || !args.count("-markersY") || !args.count("-markerLength") || !args.count("-markerSeparation") || !args.count("-dictHandle")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -markersX -markersY -markerLength -markerSeparation -dictHandle", TCL_STATIC);
        return TCL_ERROR;
    }
    int markersX, markersY;
    float markerLength, markerSeparation;
    if (Tcl_GetIntFromObj(interp, args["-markersX"], &markersX) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-markersY"], &markersY) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-markerLength"], &markerLength) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-markerSeparation"], &markerSeparation) != TCL_OK) return TCL_ERROR;
    std::string dictHandle = Tcl_GetString(args["-dictHandle"]);
    auto it = dict_handles.find(dictHandle);
    if (it == dict_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid dictionary handle", TCL_STATIC);
        return TCL_ERROR;
    }
    auto board = GridBoard::create(markersX, markersY, markerLength, markerSeparation, it->second);
    std::string handle = "board_" + std::to_string(++board_counter);
    board_handles[handle] = board;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// Registration function for aruco commands
extern "C" DLLEXPORT void RegisterArucoCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::aruco::getPredefinedDictionary", OpencvArucoGetPredefinedDictionary_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::aruco::drawMarker", OpencvArucoDrawMarker_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::aruco::detectMarkers", OpencvArucoDetectMarkers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::aruco::drawDetectedMarkers", OpencvArucoDrawDetectedMarkers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::aruco::estimatePoseSingleMarkers", OpencvArucoEstimatePoseSingleMarkers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::aruco::estimatePoseBoard", OpencvArucoEstimatePoseBoard_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::aruco::refineDetectedMarkers", OpencvArucoRefineDetectedMarkers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::aruco::createGridBoard", OpencvArucoCreateGridBoard_Cmd, nullptr, nullptr);
} 