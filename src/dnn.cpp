#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/dnn.hpp>
#include <unordered_map>
#include <string>
#include <vector>

// Handle management for dnn::Net objects
static std::unordered_map<std::string, cv::dnn::Net> net_handles;
static int net_counter = 0;

// opencv::dnnReadNet modelPath [configPath] [framework]
TCL_CMD_IMPL(OpencvDnnReadNet) {
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "modelPath ?configPath? ?framework?");
        return TCL_ERROR;
    }
    std::string model = Tcl_GetString(objv[1]);
    std::string config = (objc >= 3) ? Tcl_GetString(objv[2]) : "";
    std::string framework = (objc == 4) ? Tcl_GetString(objv[3]) : "";
    cv::dnn::Net net = cv::dnn::readNet(model, config, framework);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::dnnSetInput net_handle blob
TCL_CMD_IMPL(OpencvDnnSetInput) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle blob");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat blob = MatWrapper::GetMatFromObj(interp, objv[2]);
    it->second.setInput(blob);
    return TCL_OK;
}

// opencv::dnnForward net_handle [outputName]
TCL_CMD_IMPL(OpencvDnnForward) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle ?outputName?");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat out;
    if (objc == 3) {
        std::string outName = Tcl_GetString(objv[2]);
        out = it->second.forward(outName);
    } else {
        out = it->second.forward();
    }
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// opencv::dnnGetLayerNames net_handle
TCL_CMD_IMPL(OpencvDnnGetLayerNames) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::vector<std::string> names = it->second.getLayerNames();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& n : names) Tcl_ListObjAppendElement(interp, result, Tcl_NewStringObj(n.c_str(), -1));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::dnnGetUnconnectedOutLayers net_handle
TCL_CMD_IMPL(OpencvDnnGetUnconnectedOutLayers) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::vector<int> idxs = it->second.getUnconnectedOutLayers();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (int i : idxs) Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(i));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::dnnSetPreferableBackend net_handle backendId
TCL_CMD_IMPL(OpencvDnnSetPreferableBackend) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle backendId");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    int backend;
    if (Tcl_GetIntFromObj(interp, objv[2], &backend) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setPreferableBackend(backend);
    return TCL_OK;
}

// opencv::dnnSetPreferableTarget net_handle targetId
TCL_CMD_IMPL(OpencvDnnSetPreferableTarget) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle targetId");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    int target;
    if (Tcl_GetIntFromObj(interp, objv[2], &target) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setPreferableTarget(target);
    return TCL_OK;
}

// opencv::dnnBlobFromImage image scalefactor size mean swapRB crop
TCL_CMD_IMPL(OpencvDnnBlobFromImage) {
    if (objc != 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "image scalefactor size mean swapRB crop");
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    double scalefactor; if (Tcl_GetDoubleFromObj(interp, objv[2], &scalefactor) != TCL_OK) return TCL_ERROR;
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[3], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    int meanlen; Tcl_Obj** meanlist;
    if (Tcl_ListObjGetElements(interp, objv[4], &meanlen, &meanlist) != TCL_OK || meanlen != 3) return TCL_ERROR;
    double m0, m1, m2;
    Tcl_GetDoubleFromObj(interp, meanlist[0], &m0);
    Tcl_GetDoubleFromObj(interp, meanlist[1], &m1);
    Tcl_GetDoubleFromObj(interp, meanlist[2], &m2);
    int swapRB, crop;
    if (Tcl_GetIntFromObj(interp, objv[5], &swapRB) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[6], &crop) != TCL_OK) return TCL_ERROR;
    cv::Mat blob = cv::dnn::blobFromImage(img, scalefactor, cv::Size(w, h), cv::Scalar(m0, m1, m2), swapRB, crop);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, blob));
    return TCL_OK;
}

// opencv::dnnBlobFromImages imageList scalefactor size mean swapRB crop
TCL_CMD_IMPL(OpencvDnnBlobFromImages) {
    if (objc != 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "imageList scalefactor size mean swapRB crop");
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 1) return TCL_ERROR;
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) return TCL_ERROR;
        images.push_back(img);
    }
    double scalefactor; if (Tcl_GetDoubleFromObj(interp, objv[2], &scalefactor) != TCL_OK) return TCL_ERROR;
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[3], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    int meanlen; Tcl_Obj** meanlist;
    if (Tcl_ListObjGetElements(interp, objv[4], &meanlen, &meanlist) != TCL_OK || meanlen != 3) return TCL_ERROR;
    double m0, m1, m2;
    Tcl_GetDoubleFromObj(interp, meanlist[0], &m0);
    Tcl_GetDoubleFromObj(interp, meanlist[1], &m1);
    Tcl_GetDoubleFromObj(interp, meanlist[2], &m2);
    int swapRB, crop;
    if (Tcl_GetIntFromObj(interp, objv[5], &swapRB) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[6], &crop) != TCL_OK) return TCL_ERROR;
    cv::Mat blob = cv::dnn::blobFromImages(images, scalefactor, cv::Size(w, h), cv::Scalar(m0, m1, m2), swapRB, crop);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, blob));
    return TCL_OK;
}

void RegisterDnnCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::dnnReadNet", OpencvDnnReadNet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetInput", OpencvDnnSetInput_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnForward", OpencvDnnForward_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetLayerNames", OpencvDnnGetLayerNames_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetUnconnectedOutLayers", OpencvDnnGetUnconnectedOutLayers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetPreferableBackend", OpencvDnnSetPreferableBackend_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetPreferableTarget", OpencvDnnSetPreferableTarget_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnBlobFromImage", OpencvDnnBlobFromImage_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnBlobFromImages", OpencvDnnBlobFromImages_Cmd, nullptr, nullptr);
} 