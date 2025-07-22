#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/calib3d.hpp>

// Helper: parse list of list of points (for object/image points)
static std::vector<std::vector<cv::Point3f>> parse_point3f_list_list(Tcl_Interp* interp, Tcl_Obj* obj) {
    int len; Tcl_Obj** outer;
    std::vector<std::vector<cv::Point3f>> result;
    if (Tcl_ListObjGetElements(interp, obj, &len, &outer) != TCL_OK) return result;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** plist;
        if (Tcl_ListObjGetElements(interp, outer[i], &plen, &plist) != TCL_OK) continue;
        std::vector<cv::Point3f> pts;
        for (int j=0; j<plen; ++j) {
            int dlen; Tcl_Obj** dlist;
            if (Tcl_ListObjGetElements(interp, plist[j], &dlen, &dlist) != TCL_OK || dlen != 3) continue;
            double x, y, z;
            Tcl_GetDoubleFromObj(interp, dlist[0], &x);
            Tcl_GetDoubleFromObj(interp, dlist[1], &y);
            Tcl_GetDoubleFromObj(interp, dlist[2], &z);
            pts.emplace_back((float)x, (float)y, (float)z);
        }
        result.push_back(pts);
    }
    return result;
}
static std::vector<std::vector<cv::Point2f>> parse_point2f_list_list(Tcl_Interp* interp, Tcl_Obj* obj) {
    int len; Tcl_Obj** outer;
    std::vector<std::vector<cv::Point2f>> result;
    if (Tcl_ListObjGetElements(interp, obj, &len, &outer) != TCL_OK) return result;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** plist;
        if (Tcl_ListObjGetElements(interp, outer[i], &plen, &plist) != TCL_OK) continue;
        std::vector<cv::Point2f> pts;
        for (int j=0; j<plen; ++j) {
            int dlen; Tcl_Obj** dlist;
            if (Tcl_ListObjGetElements(interp, plist[j], &dlen, &dlist) != TCL_OK || dlen != 2) continue;
            double x, y;
            Tcl_GetDoubleFromObj(interp, dlist[0], &x);
            Tcl_GetDoubleFromObj(interp, dlist[1], &y);
            pts.emplace_back((float)x, (float)y);
        }
        result.push_back(pts);
    }
    return result;
}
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
// opencv::findChessboardCorners image patternSizeList
TCL_CMD_IMPL(OpencvFindChessboardCorners) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "image patternSizeList");
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (image.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid image"), TCL_STATIC);
        return TCL_ERROR;
    }
    // patternSizeList: {cols rows}
    cv::Size patternSize = OpenCVUtils::GetSizeFromList(interp, objv[2]);
    if (patternSize.width <= 0 || patternSize.height <= 0) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid pattern size"), TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point2f> corners;
    bool found = cv::findChessboardCorners(image, patternSize, corners);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : corners) {
        Tcl_ListObjAppendElement(interp, resultList, OpenCVUtils::CreatePointList(interp, pt));
    }
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewBooleanObj(found));
    Tcl_ListObjAppendElement(interp, result, resultList);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::calibrateCamera objectPoints imagePoints imageSize
TCL_CMD_IMPL(OpencvCalibrateCamera) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "objectPoints imagePoints imageSize");
        return TCL_ERROR;
    }
    auto objectPoints = parse_point3f_list_list(interp, objv[1]);
    auto imagePoints = parse_point2f_list_list(interp, objv[2]);
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[3], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    cv::Size imageSize(w, h);
    cv::Mat cameraMatrix, distCoeffs;
    std::vector<cv::Mat> rvecs, tvecs;
    double err = cv::calibrateCamera(objectPoints, imagePoints, imageSize, cameraMatrix, distCoeffs, rvecs, tvecs);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, cameraMatrix));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, distCoeffs));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(err));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::solvePnP objectPoints imagePoints cameraMatrix distCoeffs
TCL_CMD_IMPL(OpencvSolvePnP) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "objectPoints imagePoints cameraMatrix distCoeffs");
        return TCL_ERROR;
    }
    auto objectPoints = parse_point3f_list_list(interp, objv[1]);
    auto imagePoints = parse_point2f_list_list(interp, objv[2]);
    if (objectPoints.empty() || imagePoints.empty()) return TCL_ERROR;
    cv::Mat cameraMatrix = MatWrapper::GetMatFromObj(interp, objv[3]);
    cv::Mat distCoeffs = MatWrapper::GetMatFromObj(interp, objv[4]);
    cv::Mat rvec, tvec;
    bool ok = cv::solvePnP(objectPoints[0], imagePoints[0], cameraMatrix, distCoeffs, rvec, tvec);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, rvec));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, tvec));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewBooleanObj(ok));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::findFundamentalMat points1 points2
TCL_CMD_IMPL(OpencvFindFundamentalMat) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "points1 points2");
        return TCL_ERROR;
    }
    auto pts1 = parse_point2f_list_list(interp, objv[1]);
    auto pts2 = parse_point2f_list_list(interp, objv[2]);
    if (pts1.empty() || pts2.empty()) return TCL_ERROR;
    cv::Mat F = cv::findFundamentalMat(pts1[0], pts2[0]);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, F));
    return TCL_OK;
}
// opencv::findHomography srcPoints dstPoints
TCL_CMD_IMPL(OpencvFindHomography) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "srcPoints dstPoints");
        return TCL_ERROR;
    }
    auto src = parse_point2f_list_list(interp, objv[1]);
    auto dst = parse_point2f_list_list(interp, objv[2]);
    if (src.empty() || dst.empty()) return TCL_ERROR;
    cv::Mat H = cv::findHomography(src[0], dst[0]);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, H));
    return TCL_OK;
}
// opencv::projectPoints objectPoints rvec tvec cameraMatrix distCoeffs
TCL_CMD_IMPL(OpencvProjectPoints) {
    if (objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "objectPoints rvec tvec cameraMatrix distCoeffs");
        return TCL_ERROR;
    }
    auto objectPoints = parse_point3f_list_list(interp, objv[1]);
    cv::Mat rvec = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat tvec = MatWrapper::GetMatFromObj(interp, objv[3]);
    cv::Mat cameraMatrix = MatWrapper::GetMatFromObj(interp, objv[4]);
    cv::Mat distCoeffs = MatWrapper::GetMatFromObj(interp, objv[5]);
    std::vector<cv::Point2f> imagePoints;
    cv::projectPoints(objectPoints[0], rvec, tvec, cameraMatrix, distCoeffs, imagePoints);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : imagePoints) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
        Tcl_ListObjAppendElement(interp, resultList, ptList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::triangulatePoints projMat1 projMat2 points1 points2
TCL_CMD_IMPL(OpencvTriangulatePoints) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "projMat1 projMat2 points1 points2");
        return TCL_ERROR;
    }
    cv::Mat P1 = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat P2 = MatWrapper::GetMatFromObj(interp, objv[2]);
    auto pts1 = parse_point2f_list_list(interp, objv[3]);
    auto pts2 = parse_point2f_list_list(interp, objv[4]);
    if (pts1.empty() || pts2.empty()) return TCL_ERROR;
    cv::Mat points4D;
    cv::triangulatePoints(P1, P2, pts1[0], pts2[0], points4D);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, points4D));
    return TCL_OK;
}
// opencv::stereoCalibrate objectPoints imagePoints1 imagePoints2 imageSize
TCL_CMD_IMPL(OpencvStereoCalibrate) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "objectPoints imagePoints1 imagePoints2 imageSize");
        return TCL_ERROR;
    }
    auto objectPoints = parse_point3f_list_list(interp, objv[1]);
    auto imagePoints1 = parse_point2f_list_list(interp, objv[2]);
    auto imagePoints2 = parse_point2f_list_list(interp, objv[3]);
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[4], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    cv::Size imageSize(w, h);
    cv::Mat cameraMatrix1, distCoeffs1, cameraMatrix2, distCoeffs2, R, T, E, F;
    double err = cv::stereoCalibrate(objectPoints, imagePoints1, imagePoints2, cameraMatrix1, distCoeffs1, cameraMatrix2, distCoeffs2, imageSize, R, T, E, F);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, cameraMatrix1));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, distCoeffs1));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, cameraMatrix2));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, distCoeffs2));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, R));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, T));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, E));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, F));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(err));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::stereoRectify cameraMatrix1 distCoeffs1 cameraMatrix2 distCoeffs2 imageSize R T
TCL_CMD_IMPL(OpencvStereoRectify) {
    if (objc != 8) {
        Tcl_WrongNumArgs(interp, 1, objv, "cameraMatrix1 distCoeffs1 cameraMatrix2 distCoeffs2 imageSize R T");
        return TCL_ERROR;
    }
    cv::Mat cameraMatrix1 = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat distCoeffs1 = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat cameraMatrix2 = MatWrapper::GetMatFromObj(interp, objv[3]);
    cv::Mat distCoeffs2 = MatWrapper::GetMatFromObj(interp, objv[4]);
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[5], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    cv::Size imageSize(w, h);
    cv::Mat R = MatWrapper::GetMatFromObj(interp, objv[6]);
    cv::Mat T = MatWrapper::GetMatFromObj(interp, objv[7]);
    cv::Mat R1, R2, P1, P2, Q;
    cv::stereoRectify(cameraMatrix1, distCoeffs1, cameraMatrix2, distCoeffs2, imageSize, R, T, R1, R2, P1, P2, Q);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, R1));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, R2));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, P1));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, P2));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, Q));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::undistortPoints src cameraMatrix distCoeffs
TCL_CMD_IMPL(OpencvUndistortPoints) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src cameraMatrix distCoeffs");
        return TCL_ERROR;
    }
    auto src = parse_point2f_list_list(interp, objv[1]);
    cv::Mat cameraMatrix = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat distCoeffs = MatWrapper::GetMatFromObj(interp, objv[3]);
    std::vector<cv::Point2f> dst;
    cv::undistortPoints(src[0], dst, cameraMatrix, distCoeffs);
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : dst) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
        Tcl_ListObjAppendElement(interp, resultList, ptList);
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::initUndistortRectifyMap cameraMatrix distCoeffs R P size
TCL_CMD_IMPL(OpencvInitUndistortRectifyMap) {
    if (objc != 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "cameraMatrix distCoeffs R P size");
        return TCL_ERROR;
    }
    cv::Mat cameraMatrix = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat distCoeffs = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat R = MatWrapper::GetMatFromObj(interp, objv[3]);
    cv::Mat P = MatWrapper::GetMatFromObj(interp, objv[4]);
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[5], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    cv::Size size(w, h);
    cv::Mat map1, map2;
    cv::initUndistortRectifyMap(cameraMatrix, distCoeffs, R, P, size, CV_32FC1, map1, map2);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, map1));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, map2));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::reprojectImageTo3D disparity Q
TCL_CMD_IMPL(OpencvReprojectImageTo3D) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "disparity Q");
        return TCL_ERROR;
    }
    cv::Mat disparity = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat Q = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat points3D;
    cv::reprojectImageTo3D(disparity, points3D, Q);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, points3D));
    return TCL_OK;
}
// Registration function for calib3d commands
void RegisterCalib3dCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::calib3d::findChessboardCorners", OpencvFindChessboardCorners_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::calibrateCamera", OpencvCalibrateCamera_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::solvePnP", OpencvSolvePnP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::findFundamentalMat", OpencvFindFundamentalMat_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::findHomography", OpencvFindHomography_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::projectPoints", OpencvProjectPoints_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::triangulatePoints", OpencvTriangulatePoints_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereoCalibrate", OpencvStereoCalibrate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stereoRectify", OpencvStereoRectify_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::undistortPoints", OpencvUndistortPoints_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::initUndistortRectifyMap", OpencvInitUndistortRectifyMap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::reprojectImageTo3D", OpencvReprojectImageTo3D_Cmd, nullptr, nullptr);
} 