#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/features2d.hpp>
#include <unordered_map>

// Handle management for detectors and matchers
static std::unordered_map<std::string, cv::Ptr<cv::Feature2D>> detector_handles;
static std::unordered_map<std::string, cv::Ptr<cv::BFMatcher>> bfmatcher_handles;
static int detector_counter = 0;
static int matcher_counter = 0;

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

// good_features_to_track command implementation
TCL_CMD_IMPL(OpencvGoodFeaturesToTrack) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-img val? ?-maxCorners val? ?-qualityLevel val?");
        return TCL_ERROR;
    }
    
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }

    cv::Mat img;
    int maxCorners = 25;
    double qualityLevel = 0.01;

    if (args.count("-img")) {
        img = MatWrapper::GetMatFromObj(interp, args["-img"]);
        if (img.empty()) {
            Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
            return TCL_ERROR;
        }
    } else {
        Tcl_SetResult(interp, const_cast<char*>("Missing -img argument"), TCL_STATIC);
        return TCL_ERROR;
    }

    if (args.count("-maxCorners")) {
        if (Tcl_GetIntFromObj(interp, args["-maxCorners"], &maxCorners) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    if (args.count("-qualityLevel")) {
        if (Tcl_GetDoubleFromObj(interp, args["-qualityLevel"], &qualityLevel) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    std::vector<cv::Point2f> corners;
    cv::goodFeaturesToTrack(img, corners, maxCorners, qualityLevel, 10.0);
    
    // Convert corners to TCL list
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& corner : corners) {
        Tcl_ListObjAppendElement(interp, resultList, OpenCVUtils::CreatePointList(interp, corner));
    }
    
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}

// corner_harris command implementation
TCL_CMD_IMPL(OpencvCornerHarris) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-img val? ?-blockSize val? ?-ksize val?");
        return TCL_ERROR;
    }
    
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }

    cv::Mat img;
    int blockSize = 2;
    int ksize = 3;

    if (args.count("-img")) {
        img = MatWrapper::GetMatFromObj(interp, args["-img"]);
        if (img.empty()) {
            Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
            return TCL_ERROR;
        }
    } else {
        Tcl_SetResult(interp, const_cast<char*>("Missing -img argument"), TCL_STATIC);
        return TCL_ERROR;
    }

    if (args.count("-blockSize")) {
        if (Tcl_GetIntFromObj(interp, args["-blockSize"], &blockSize) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    if (args.count("-ksize")) {
        if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    cv::Mat dst;
    cv::cornerHarris(img, dst, blockSize, ksize, 0.04);
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
} 

// opencv::SIFT_create
TCL_CMD_IMPL(OpencvSIFTCreate) {
    std::string handle = "sift_" + std::to_string(++detector_counter);
    detector_handles[handle] = cv::SIFT::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::ORB_create
TCL_CMD_IMPL(OpencvORBCreate) {
    std::string handle = "orb_" + std::to_string(++detector_counter);
    detector_handles[handle] = cv::ORB::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::BRISK_create
TCL_CMD_IMPL(OpencvBRISKCreate) {
    std::string handle = "brisk_" + std::to_string(++detector_counter);
    detector_handles[handle] = cv::BRISK::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::AKAZE_create
TCL_CMD_IMPL(OpencvAKAZECreate) {
    std::string handle = "akaze_" + std::to_string(++detector_counter);
    detector_handles[handle] = cv::AKAZE::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::FAST_create
TCL_CMD_IMPL(OpencvFASTCreate) {
    std::string handle = "fast_" + std::to_string(++detector_counter);
    detector_handles[handle] = cv::FastFeatureDetector::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::detectKeypoints detector_handle img
TCL_CMD_IMPL(OpencvDetectKeypoints) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-detector_handle val? -img val");
        return TCL_ERROR;
    }
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    std::string handle;
    if (args.count("-detector_handle")) {
        handle = Tcl_GetString(args["-detector_handle"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -detector_handle argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto it = detector_handles.find(handle);
    if (it == detector_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid detector handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img;
    if (args.count("-img")) {
        img = MatWrapper::GetMatFromObj(interp, args["-img"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -img argument", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::KeyPoint> keypoints;
    it->second->detect(img, keypoints);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& kp : keypoints) {
        Tcl_Obj* kpList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.pt.x));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.pt.y));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.size));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.angle));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.response));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewIntObj(kp.octave));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewIntObj(kp.class_id));
        Tcl_ListObjAppendElement(interp, resultList, kpList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::computeDescriptors detector_handle img keypoints
TCL_CMD_IMPL(OpencvComputeDescriptors) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-detector_handle val? -img val? -keypoints val?");
        return TCL_ERROR;
    }
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    std::string handle;
    if (args.count("-detector_handle")) {
        handle = Tcl_GetString(args["-detector_handle"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -detector_handle argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto it = detector_handles.find(handle);
    if (it == detector_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid detector handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img;
    if (args.count("-img")) {
        img = MatWrapper::GetMatFromObj(interp, args["-img"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -img argument", TCL_STATIC);
        return TCL_ERROR;
    }
    int len; Tcl_Obj** klist;
    if (Tcl_ListObjGetElements(interp, args["-keypoints"], &len, &klist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::KeyPoint> keypoints;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, klist[i], &plen, &ptlist) != TCL_OK || plen < 2) continue;
        double x, y, size = 1.0, angle = -1.0, response = 0.0; int octave = 0, class_id = -1;
        Tcl_GetDoubleFromObj(interp, ptlist[0], &x);
        Tcl_GetDoubleFromObj(interp, ptlist[1], &y);
        if (plen > 2) Tcl_GetDoubleFromObj(interp, ptlist[2], &size);
        if (plen > 3) Tcl_GetDoubleFromObj(interp, ptlist[3], &angle);
        if (plen > 4) Tcl_GetDoubleFromObj(interp, ptlist[4], &response);
        if (plen > 5) Tcl_GetIntFromObj(interp, ptlist[5], &octave);
        if (plen > 6) Tcl_GetIntFromObj(interp, ptlist[6], &class_id);
        keypoints.emplace_back(cv::KeyPoint((float)x, (float)y, (float)size, (float)angle, (float)response, octave, class_id));
    }
    cv::Mat descriptors;
    it->second->compute(img, keypoints, descriptors);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, descriptors));
    return TCL_OK;
}
// opencv::detectAndCompute detector_handle img
TCL_CMD_IMPL(OpencvDetectAndCompute) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-detector_handle val? -img val?");
        return TCL_ERROR;
    }
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    std::string handle;
    if (args.count("-detector_handle")) {
        handle = Tcl_GetString(args["-detector_handle"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -detector_handle argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto it = detector_handles.find(handle);
    if (it == detector_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid detector handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img;
    if (args.count("-img")) {
        img = MatWrapper::GetMatFromObj(interp, args["-img"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -img argument", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::KeyPoint> keypoints;
    cv::Mat descriptors;
    it->second->detectAndCompute(img, cv::noArray(), keypoints, descriptors);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& kp : keypoints) {
        Tcl_Obj* kpList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.pt.x));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.pt.y));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.size));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.angle));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewDoubleObj(kp.response));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewIntObj(kp.octave));
        Tcl_ListObjAppendElement(interp, kpList, Tcl_NewIntObj(kp.class_id));
        Tcl_ListObjAppendElement(interp, resultList, kpList);
    }
    Tcl_Obj* outList = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, outList, resultList);
    Tcl_ListObjAppendElement(interp, outList, MatWrapper::CreateTclObj(interp, descriptors));
    Tcl_SetObjResult(interp, outList);
    return TCL_OK;
}
// opencv::BFMatcher_create
TCL_CMD_IMPL(OpencvBFMatcherCreate) {
    std::string handle = "bfmatcher_" + std::to_string(++matcher_counter);
    bfmatcher_handles[handle] = cv::BFMatcher::create();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::BFMatcher_match matcher_handle desc1 desc2
TCL_CMD_IMPL(OpencvBFMatcherMatch) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-matcher_handle val? -desc1 val? -desc2 val?");
        return TCL_ERROR;
    }
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    std::string handle;
    if (args.count("-matcher_handle")) {
        handle = Tcl_GetString(args["-matcher_handle"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -matcher_handle argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto it = bfmatcher_handles.find(handle);
    if (it == bfmatcher_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid matcher handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat desc1;
    if (args.count("-desc1")) {
        desc1 = MatWrapper::GetMatFromObj(interp, args["-desc1"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -desc1 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat desc2;
    if (args.count("-desc2")) {
        desc2 = MatWrapper::GetMatFromObj(interp, args["-desc2"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -desc2 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::DMatch> matches;
    it->second->match(desc1, desc2, matches);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& m : matches) {
        Tcl_Obj* mList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, mList, Tcl_NewIntObj(m.queryIdx));
        Tcl_ListObjAppendElement(interp, mList, Tcl_NewIntObj(m.trainIdx));
        Tcl_ListObjAppendElement(interp, mList, Tcl_NewDoubleObj(m.distance));
        Tcl_ListObjAppendElement(interp, resultList, mList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::BFMatcher_knnMatch matcher_handle desc1 desc2 k
TCL_CMD_IMPL(OpencvBFMatcherKnnMatch) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "?-matcher_handle val? -desc1 val? -desc2 val? -k val?");
        return TCL_ERROR;
    }
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) {
        return TCL_ERROR;
    }
    std::string handle;
    if (args.count("-matcher_handle")) {
        handle = Tcl_GetString(args["-matcher_handle"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -matcher_handle argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto it = bfmatcher_handles.find(handle);
    if (it == bfmatcher_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid matcher handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat desc1;
    if (args.count("-desc1")) {
        desc1 = MatWrapper::GetMatFromObj(interp, args["-desc1"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -desc1 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat desc2;
    if (args.count("-desc2")) {
        desc2 = MatWrapper::GetMatFromObj(interp, args["-desc2"]);
    } else {
        Tcl_SetResult(interp, (char*)"Missing -desc2 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    int k;
    if (args.count("-k")) {
        if (Tcl_GetIntFromObj(interp, args["-k"], &k) != TCL_OK) {
            return TCL_ERROR;
        }
    } else {
        Tcl_SetResult(interp, (char*)"Missing -k argument", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<std::vector<cv::DMatch>> matches;
    it->second->knnMatch(desc1, desc2, matches, k);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& group : matches) {
        Tcl_Obj* groupList = Tcl_NewListObj(0, nullptr);
        for (const auto& m : group) {
            Tcl_Obj* mList = Tcl_NewListObj(0, nullptr);
            Tcl_ListObjAppendElement(interp, mList, Tcl_NewIntObj(m.queryIdx));
            Tcl_ListObjAppendElement(interp, mList, Tcl_NewIntObj(m.trainIdx));
            Tcl_ListObjAppendElement(interp, mList, Tcl_NewDoubleObj(m.distance));
            Tcl_ListObjAppendElement(interp, groupList, mList);
        }
        Tcl_ListObjAppendElement(interp, resultList, groupList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}

// Registration function for feature detection commands
void RegisterFeatureDetectionCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::features2d::cornerHarris", OpencvCornerHarris_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::siftCreate", OpencvSIFTCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::orbCreate", OpencvORBCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::briskCreate", OpencvBRISKCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::akazeCreate", OpencvAKAZECreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::fastCreate", OpencvFASTCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::detectKeypoints", OpencvDetectKeypoints_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::computeDescriptors", OpencvComputeDescriptors_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::detectAndCompute", OpencvDetectAndCompute_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::bfMatcherCreate", OpencvBFMatcherCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::bfMatcherMatch", OpencvBFMatcherMatch_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::features2d::bfMatcherKnnMatch", OpencvBFMatcherKnnMatch_Cmd, nullptr, nullptr);
} 