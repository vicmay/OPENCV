#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/aruco.hpp>
#include <opencv2/objdetect/aruco_dictionary.hpp>
#include <opencv2/objdetect/aruco_board.hpp>
#include <unordered_map>
#include <string>

using namespace cv;
using namespace cv::aruco;

// Handle management for dictionaries, detectors, boards, etc.
static std::unordered_map<std::string, cv::aruco::Dictionary> dict_handles;
static std::unordered_map<std::string, cv::Ptr<cv::aruco::GridBoard>> board_handles;
static int dict_counter = 0, board_counter = 0;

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
// Helper: Convert Tcl list to vector<vector<Point2f>>
static std::vector<std::vector<cv::Point2f>> GetCornersVecFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    std::vector<std::vector<cv::Point2f>> corners;
    Tcl_Obj** outerElems;
    int outerLen;
    if (Tcl_ListObjGetElements(interp, obj, &outerLen, &outerElems) != TCL_OK) return corners;
    for (int i = 0; i < outerLen; ++i) {
        std::vector<cv::Point2f> pts;
        Tcl_Obj** innerElems;
        int innerLen;
        if (Tcl_ListObjGetElements(interp, outerElems[i], &innerLen, &innerElems) != TCL_OK) continue;
        for (int j = 0; j < innerLen; ++j) {
            Tcl_Obj** ptElems;
            int ptLen;
            if (Tcl_ListObjGetElements(interp, innerElems[j], &ptLen, &ptElems) != TCL_OK || ptLen != 2) continue;
            float x = atof(Tcl_GetString(ptElems[0]));
            float y = atof(Tcl_GetString(ptElems[1]));
            pts.emplace_back(x, y);
        }
        corners.push_back(pts);
    }
    return corners;
}
// Helper: Convert Tcl list to vector<int>
static std::vector<int> GetIntVecFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    std::vector<int> ids;
    Tcl_Obj** elems;
    int len;
    if (Tcl_ListObjGetElements(interp, obj, &len, &elems) != TCL_OK) return ids;
    for (int i = 0; i < len; ++i) {
        int id;
        if (Tcl_GetIntFromObj(interp, elems[i], &id) != TCL_OK) continue;
        ids.push_back(id);
    }
    return ids;
}
// Helper: Convert vector<vector<Point2f>> to Tcl list
static Tcl_Obj* CornersVecToObj(Tcl_Interp* interp, const std::vector<std::vector<cv::Point2f>>& corners) {
    Tcl_Obj* outer = Tcl_NewListObj(0, nullptr);
    for (const auto& pts : corners) {
        Tcl_Obj* inner = Tcl_NewListObj(0, nullptr);
        for (const auto& pt : pts) {
            Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
            Tcl_ListObjAppendElement(interp, inner, ptList);
        }
        Tcl_ListObjAppendElement(interp, outer, inner);
    }
    return outer;
}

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
    auto dict = cv::aruco::getPredefinedDictionary(dictId);
    std::string handle = "dict_" + std::to_string(++dict_counter);
    dict_handles[handle] = dict;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::aruco::drawMarker -dictHandle val -id val -sidePixels val -out val
TCL_CMD_IMPL(OpencvArucoDrawMarker) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-dictHandle") || !args.count("-id") || !args.count("-sidePixels")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -dictHandle -id -sidePixels", TCL_STATIC);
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
    it->second.generateImageMarker(id, sidePixels, markerImg);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(markerImg));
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
    cv::aruco::detectMarkers(image, cv::makePtr<cv::aruco::Dictionary>(it->second), corners, ids);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, CornersVecToObj(interp, corners));
    Tcl_Obj* idsObj = Tcl_NewListObj(0, nullptr);
    for (int id : ids) Tcl_ListObjAppendElement(interp, idsObj, Tcl_NewIntObj(id));
    Tcl_ListObjAppendElement(interp, result, idsObj);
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
    std::vector<std::vector<cv::Point2f>> corners = GetCornersVecFromObj(interp, args["-corners"]);
    std::vector<int> ids;
    if (args.count("-ids")) ids = GetIntVecFromObj(interp, args["-ids"]);
    drawDetectedMarkers(image, corners, ids);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(image));
    return TCL_OK;
}
// TCL: opencv::aruco::estimatePoseSingleMarkers -corners val -markerLength val -cameraMatrix val -distCoeffs val
TCL_CMD_IMPL(OpencvArucoEstimatePoseSingleMarkers) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-corners") || !args.count("-markerLength") || !args.count("-cameraMatrix") || !args.count("-distCoeffs")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -corners -markerLength -cameraMatrix -distCoeffs", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<std::vector<cv::Point2f>> corners = GetCornersVecFromObj(interp, args["-corners"]);
    double markerLength;
    if (Tcl_GetDoubleFromObj(interp, args["-markerLength"], &markerLength) != TCL_OK) return TCL_ERROR;
    cv::Mat cameraMatrix = MatWrapper::GetMatFromObj(interp, args["-cameraMatrix"]);
    cv::Mat distCoeffs = MatWrapper::GetMatFromObj(interp, args["-distCoeffs"]);
    std::vector<cv::Vec3d> rvecs, tvecs;
    estimatePoseSingleMarkers(corners, markerLength, cameraMatrix, distCoeffs, rvecs, tvecs);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (size_t i = 0; i < rvecs.size(); ++i) {
        Tcl_Obj* pose = Tcl_NewListObj(0, nullptr);
        for (int j = 0; j < 3; ++j) Tcl_ListObjAppendElement(interp, pose, Tcl_NewDoubleObj(rvecs[i][j]));
        for (int j = 0; j < 3; ++j) Tcl_ListObjAppendElement(interp, pose, Tcl_NewDoubleObj(tvecs[i][j]));
        Tcl_ListObjAppendElement(interp, result, pose);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::aruco::estimatePoseBoard -corners val -ids val -boardHandle val -cameraMatrix val -distCoeffs val
TCL_CMD_IMPL(OpencvArucoEstimatePoseBoard) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-corners") || !args.count("-ids") || !args.count("-boardHandle") || !args.count("-cameraMatrix") || !args.count("-distCoeffs")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -corners -ids -boardHandle -cameraMatrix -distCoeffs", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<std::vector<cv::Point2f>> corners = GetCornersVecFromObj(interp, args["-corners"]);
    std::vector<int> ids = GetIntVecFromObj(interp, args["-ids"]);
    std::string boardHandle = Tcl_GetString(args["-boardHandle"]);
    auto it = board_handles.find(boardHandle);
    if (it == board_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid board handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat cameraMatrix = MatWrapper::GetMatFromObj(interp, args["-cameraMatrix"]);
    cv::Mat distCoeffs = MatWrapper::GetMatFromObj(interp, args["-distCoeffs"]);
    cv::Vec3d rvec, tvec;
    int valid = estimatePoseBoard(corners, ids, it->second, cameraMatrix, distCoeffs, rvec, tvec);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(valid));
    for (int j = 0; j < 3; ++j) Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(rvec[j]));
    for (int j = 0; j < 3; ++j) Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(tvec[j]));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::aruco::refineDetectedMarkers -image val -boardHandle val -corners val -ids val -rejected val -cameraMatrix val -distCoeffs val
TCL_CMD_IMPL(OpencvArucoRefineDetectedMarkers) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-boardHandle") || !args.count("-corners") || !args.count("-ids") || !args.count("-rejected") || !args.count("-cameraMatrix") || !args.count("-distCoeffs")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -image -boardHandle -corners -ids -rejected -cameraMatrix -distCoeffs", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::string boardHandle = Tcl_GetString(args["-boardHandle"]);
    auto it = board_handles.find(boardHandle);
    if (it == board_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid board handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<std::vector<cv::Point2f>> corners = GetCornersVecFromObj(interp, args["-corners"]);
    std::vector<int> ids = GetIntVecFromObj(interp, args["-ids"]);
    std::vector<std::vector<cv::Point2f>> rejected = GetCornersVecFromObj(interp, args["-rejected"]);
    cv::Mat cameraMatrix = MatWrapper::GetMatFromObj(interp, args["-cameraMatrix"]);
    cv::Mat distCoeffs = MatWrapper::GetMatFromObj(interp, args["-distCoeffs"]);
    refineDetectedMarkers(image, it->second, corners, ids, rejected, cameraMatrix, distCoeffs);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, CornersVecToObj(interp, corners));
    Tcl_ListObjAppendElement(interp, result, CornersVecToObj(interp, rejected));
    Tcl_SetObjResult(interp, result);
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
    double markerLengthD, markerSeparationD;
    if (Tcl_GetIntFromObj(interp, args["-markersX"], &markersX) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-markersY"], &markersY) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-markerLength"], &markerLengthD) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-markerSeparation"], &markerSeparationD) != TCL_OK) return TCL_ERROR;
    float markerLength = static_cast<float>(markerLengthD);
    float markerSeparation = static_cast<float>(markerSeparationD);
    std::string dictHandle = Tcl_GetString(args["-dictHandle"]);
    auto it = dict_handles.find(dictHandle);
    if (it == dict_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid dictionary handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Ptr<cv::aruco::GridBoard> board = cv::makePtr<cv::aruco::GridBoard>(cv::Size(markersX, markersY), markerLength, markerSeparation, it->second);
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