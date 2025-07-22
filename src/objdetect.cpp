#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <unordered_map>

// Handle management for HOGDescriptor and QRCodeDetector
static std::unordered_map<std::string, cv::Ptr<cv::HOGDescriptor>> hog_handles;
static std::unordered_map<std::string, cv::Ptr<cv::QRCodeDetector>> qr_handles;
static int hog_counter = 0;
static int qr_counter = 0;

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

// opencv::HOG_create
TCL_CMD_IMPL(OpencvHOGCreate) {
    std::string handle = "hog_" + std::to_string(++hog_counter);
    hog_handles[handle] = cv::makePtr<cv::HOGDescriptor>();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::HOG_setSVMDetector hog_handle detectorType
TCL_CMD_IMPL(OpencvHOGSetSVMDetector) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "hog_handle detectorType");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = hog_handles.find(handle);
    if (it == hog_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid HOG handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string type = Tcl_GetString(objv[2]);
    if (type == "default")
        it->second->setSVMDetector(cv::HOGDescriptor::getDefaultPeopleDetector());
    else if (type == "daimler")
        it->second->setSVMDetector(cv::HOGDescriptor::getDaimlerPeopleDetector());
    else {
        Tcl_SetResult(interp, (char*)"Unknown detectorType", TCL_STATIC);
        return TCL_ERROR;
    }
    return TCL_OK;
}
// opencv::HOG_detect hog_handle img
TCL_CMD_IMPL(OpencvHOGDetect) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "hog_handle img");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = hog_handles.find(handle);
    if (it == hog_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid HOG handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[2]);
    std::vector<cv::Point> found;
    it->second->detect(img, found);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : found) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewIntObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewIntObj(pt.y));
        Tcl_ListObjAppendElement(interp, resultList, ptList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::HOG_detectMultiScale hog_handle img
TCL_CMD_IMPL(OpencvHOGDetectMultiScale) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "hog_handle img");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = hog_handles.find(handle);
    if (it == hog_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid HOG handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[2]);
    std::vector<cv::Rect> found;
    it->second->detectMultiScale(img, found);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& rect : found) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.height));
        Tcl_ListObjAppendElement(interp, resultList, rectList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::QRCode_create
TCL_CMD_IMPL(OpencvQRCodeCreate) {
    std::string handle = "qr_" + std::to_string(++qr_counter);
    qr_handles[handle] = cv::makePtr<cv::QRCodeDetector>();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::QRCode_detect qr_handle img
TCL_CMD_IMPL(OpencvQRCodeDetect) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "qr_handle img");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = qr_handles.find(handle);
    if (it == qr_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid QRCode handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[2]);
    std::vector<cv::Point> points;
    bool found = it->second->detect(img, points);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : points) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewIntObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewIntObj(pt.y));
        Tcl_ListObjAppendElement(interp, resultList, ptList);
    }
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewBooleanObj(found));
    Tcl_ListObjAppendElement(interp, result, resultList);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::QRCode_decode qr_handle img points
TCL_CMD_IMPL(OpencvQRCodeDecode) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "qr_handle img points");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = qr_handles.find(handle);
    if (it == qr_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid QRCode handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[2]);
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, objv[3], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point> points;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, plist[i], &plen, &ptlist) != TCL_OK || plen != 2) continue;
        int x, y; Tcl_GetIntFromObj(interp, ptlist[0], &x); Tcl_GetIntFromObj(interp, ptlist[1], &y);
        points.emplace_back(x, y);
    }
    std::string decoded = it->second->decode(img, points);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(decoded.c_str(), -1));
    return TCL_OK;
}
// opencv::QRCode_detectAndDecode qr_handle img
TCL_CMD_IMPL(OpencvQRCodeDetectAndDecode) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "qr_handle img");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = qr_handles.find(handle);
    if (it == qr_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid QRCode handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[2]);
    std::vector<cv::Point> points;
    std::string decoded = it->second->detectAndDecode(img, points);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : points) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewIntObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewIntObj(pt.y));
        Tcl_ListObjAppendElement(interp, resultList, ptList);
    }
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewStringObj(decoded.c_str(), -1));
    Tcl_ListObjAppendElement(interp, result, resultList);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::groupRectangles rects groupThreshold eps
TCL_CMD_IMPL(OpencvGroupRectangles) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "rects groupThreshold eps");
        return TCL_ERROR;
    }
    int len; Tcl_Obj** rlist;
    if (Tcl_ListObjGetElements(interp, objv[1], &len, &rlist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Rect> rects;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, rlist[i], &plen, &ptlist) != TCL_OK || plen != 4) continue;
        int x, y, w, h;
        Tcl_GetIntFromObj(interp, ptlist[0], &x);
        Tcl_GetIntFromObj(interp, ptlist[1], &y);
        Tcl_GetIntFromObj(interp, ptlist[2], &w);
        Tcl_GetIntFromObj(interp, ptlist[3], &h);
        rects.emplace_back(x, y, w, h);
    }
    int groupThreshold; double eps;
    Tcl_GetIntFromObj(interp, objv[2], &groupThreshold);
    Tcl_GetDoubleFromObj(interp, objv[3], &eps);
    cv::groupRectangles(rects, groupThreshold, eps);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& rect : rects) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.height));
        Tcl_ListObjAppendElement(interp, resultList, rectList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::detectMultiScale image cascadePath ?scaleFactor? ?minNeighbors? ?minSize?
TCL_CMD_IMPL(OpencvDetectMultiScaleAdv) {
    if (objc < 3 || objc > 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "image cascadePath ?scaleFactor? ?minNeighbors? ?minSize?");
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (image.empty()) {
        Tcl_SetResult(interp, (char*)"Invalid image", TCL_STATIC);
        return TCL_ERROR;
    }
    const char* cascadePath = Tcl_GetString(objv[2]);
    cv::CascadeClassifier cascade;
    if (!cascade.load(cascadePath)) {
        Tcl_SetResult(interp, (char*)"Failed to load cascade", TCL_STATIC);
        return TCL_ERROR;
    }
    double scaleFactor = 1.1;
    int minNeighbors = 3;
    cv::Size minSize(0, 0);
    if (objc >= 4) Tcl_GetDoubleFromObj(interp, objv[3], &scaleFactor);
    if (objc >= 5) Tcl_GetIntFromObj(interp, objv[4], &minNeighbors);
    if (objc == 6) {
        int szlen; Tcl_Obj** szlist;
        if (Tcl_ListObjGetElements(interp, objv[5], &szlen, &szlist) == TCL_OK && szlen == 2) {
            int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
            minSize = cv::Size(w, h);
        }
    }
    std::vector<cv::Rect> objects;
    cascade.detectMultiScale(image, objects, scaleFactor, minNeighbors, 0, minSize);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& rect : objects) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.height));
        Tcl_ListObjAppendElement(interp, resultList, rectList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}

// opencv::detectMultiScale image cascadePath
TCL_CMD_IMPL(OpencvDetectMultiScale) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "image cascadePath");
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (image.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    const char* cascadePath = Tcl_GetString(objv[2]);
    cv::CascadeClassifier cascade;
    if (!cascade.load(cascadePath)) {
        Tcl_SetResult(interp, const_cast<char*>("Failed to load cascade"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Rect> objects;
    cascade.detectMultiScale(image, objects);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& rect : objects) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.height));
        Tcl_ListObjAppendElement(interp, resultList, rectList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}

// Registration function for objdetect commands
void RegisterObjdetectCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::objdetect::detectMultiScale", OpencvDetectMultiScale_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::HOG_create", OpencvHOGCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::HOG_setSVMDetector", OpencvHOGSetSVMDetector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::HOG_detect", OpencvHOGDetect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::HOG_detectMultiScale", OpencvHOGDetectMultiScale_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::QRCode_create", OpencvQRCodeCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::QRCode_detect", OpencvQRCodeDetect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::QRCode_decode", OpencvQRCodeDecode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::QRCode_detectAndDecode", OpencvQRCodeDetectAndDecode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::groupRectangles", OpencvGroupRectangles_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::objdetect::detectMultiScaleAdv", OpencvDetectMultiScaleAdv_Cmd, nullptr, nullptr);
} 