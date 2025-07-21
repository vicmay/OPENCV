#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <vector>
#include <string>

using namespace opencv_tcl;

// Helper: parse point, color, etc.
static cv::Point parse_point(Tcl_Interp* interp, Tcl_Obj* obj) {
    int len; Tcl_Obj** elems;
    if (Tcl_ListObjGetElements(interp, obj, &len, &elems) != TCL_OK || len != 2) return cv::Point();
    int x, y; Tcl_GetIntFromObj(interp, elems[0], &x); Tcl_GetIntFromObj(interp, elems[1], &y); return cv::Point(x, y);
}
static cv::Scalar parse_scalar(Tcl_Interp* interp, Tcl_Obj* obj) {
    int len; Tcl_Obj** elems;
    double v[4] = {0,0,0,0};
    if (Tcl_ListObjGetElements(interp, obj, &len, &elems) == TCL_OK) {
        for (int i=0; i<len && i<4; ++i) Tcl_GetDoubleFromObj(interp, elems[i], &v[i]);
    }
    return cv::Scalar(v[0], v[1], v[2], v[3]);
}

// opencv::line mat_handle pt1 pt2 color [thickness]
static int Line_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5 && objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle pt1 pt2 color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    cv::Point pt1 = parse_point(interp, objv[2]);
    cv::Point pt2 = parse_point(interp, objv[3]);
    cv::Scalar color = parse_scalar(interp, objv[4]);
    int thickness = 1;
    if (objc == 6) Tcl_GetIntFromObj(interp, objv[5], &thickness);
    cv::line(*mat, pt1, pt2, color, thickness);
    return TCL_OK;
}
// opencv::rectangle mat_handle pt1 pt2 color [thickness]
static int Rectangle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5 && objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle pt1 pt2 color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    cv::Point pt1 = parse_point(interp, objv[2]);
    cv::Point pt2 = parse_point(interp, objv[3]);
    cv::Scalar color = parse_scalar(interp, objv[4]);
    int thickness = 1;
    if (objc == 6) Tcl_GetIntFromObj(interp, objv[5], &thickness);
    cv::rectangle(*mat, pt1, pt2, color, thickness);
    return TCL_OK;
}
// opencv::circle mat_handle center radius color [thickness]
static int Circle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5 && objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle center radius color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    cv::Point center = parse_point(interp, objv[2]);
    int radius; Tcl_GetIntFromObj(interp, objv[3], &radius);
    cv::Scalar color = parse_scalar(interp, objv[4]);
    int thickness = 1;
    if (objc == 6) Tcl_GetIntFromObj(interp, objv[5], &thickness);
    cv::circle(*mat, center, radius, color, thickness);
    return TCL_OK;
}
// opencv::ellipse mat_handle center axes angle startAngle endAngle color [thickness]
static int Ellipse_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 8 && objc != 9) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle center axes angle startAngle endAngle color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    cv::Point center = parse_point(interp, objv[2]);
    cv::Size axes = parse_point(interp, objv[3]);
    double angle, startAngle, endAngle;
    Tcl_GetDoubleFromObj(interp, objv[4], &angle);
    Tcl_GetDoubleFromObj(interp, objv[5], &startAngle);
    Tcl_GetDoubleFromObj(interp, objv[6], &endAngle);
    cv::Scalar color = parse_scalar(interp, objv[7]);
    int thickness = 1;
    if (objc == 9) Tcl_GetIntFromObj(interp, objv[8], &thickness);
    cv::ellipse(*mat, center, axes, angle, startAngle, endAngle, color, thickness);
    return TCL_OK;
}
// opencv::putText mat_handle text org font scale color [thickness]
static int PutText_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 7 && objc != 8) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle text org font scale color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    const char* text = Tcl_GetString(objv[2]);
    cv::Point org = parse_point(interp, objv[3]);
    int font; double scale;
    Tcl_GetIntFromObj(interp, objv[4], &font);
    Tcl_GetDoubleFromObj(interp, objv[5], &scale);
    cv::Scalar color = parse_scalar(interp, objv[6]);
    int thickness = 1;
    if (objc == 8) Tcl_GetIntFromObj(interp, objv[7], &thickness);
    cv::putText(*mat, text, org, font, scale, color, thickness);
    return TCL_OK;
}
// opencv::polylines mat_handle points isClosed color [thickness]
static int Polylines_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5 && objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle points isClosed color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, objv[2], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point> pts;
    for (int i=0; i<len; ++i) pts.push_back(parse_point(interp, plist[i]));
    std::vector<std::vector<cv::Point>> ptsarr = {pts};
    int isClosed; Tcl_GetIntFromObj(interp, objv[3], &isClosed);
    cv::Scalar color = parse_scalar(interp, objv[4]);
    int thickness = 1;
    if (objc == 6) Tcl_GetIntFromObj(interp, objv[5], &thickness);
    cv::polylines(*mat, ptsarr, isClosed, color, thickness);
    return TCL_OK;
}
// opencv::fillPoly mat_handle points color
static int FillPoly_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle points color");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, objv[2], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<std::vector<cv::Point>> ptsarr;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, plist[i], &plen, &ptlist) != TCL_OK) continue;
        std::vector<cv::Point> pts;
        for (int j=0; j<plen; ++j) pts.push_back(parse_point(interp, ptlist[j]));
        ptsarr.push_back(pts);
    }
    cv::Scalar color = parse_scalar(interp, objv[3]);
    cv::fillPoly(*mat, ptsarr, color);
    return TCL_OK;
}
// opencv::drawMarker mat_handle position color [markerType size thickness]
static int DrawMarker_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4 || objc > 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle position color ?markerType? ?size? ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    cv::Point pos = parse_point(interp, objv[2]);
    cv::Scalar color = parse_scalar(interp, objv[3]);
    int markerType = cv::MARKER_CROSS, size = 20, thickness = 1;
    if (objc > 4) Tcl_GetIntFromObj(interp, objv[4], &markerType);
    if (objc > 5) Tcl_GetIntFromObj(interp, objv[5], &size);
    if (objc > 6) Tcl_GetIntFromObj(interp, objv[6], &thickness);
    cv::drawMarker(*mat, pos, color, markerType, size, thickness);
    return TCL_OK;
}
// opencv::arrowedLine mat_handle pt1 pt2 color [thickness]
static int ArrowedLine_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5 && objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle pt1 pt2 color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    cv::Point pt1 = parse_point(interp, objv[2]);
    cv::Point pt2 = parse_point(interp, objv[3]);
    cv::Scalar color = parse_scalar(interp, objv[4]);
    int thickness = 1;
    if (objc == 6) Tcl_GetIntFromObj(interp, objv[5], &thickness);
    cv::arrowedLine(*mat, pt1, pt2, color, thickness);
    return TCL_OK;
}
// opencv::fillConvexPoly mat_handle points color
static int FillConvexPoly_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle points color");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, objv[2], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point> pts;
    for (int i=0; i<len; ++i) pts.push_back(parse_point(interp, plist[i]));
    cv::Scalar color = parse_scalar(interp, objv[3]);
    cv::fillConvexPoly(*mat, pts, color);
    return TCL_OK;
}

// opencv::drawContours mat_handle contours contourIdx color [thickness]
static int DrawContours_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5 && objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle contours contourIdx color ?thickness?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    int len; Tcl_Obj** clist;
    if (Tcl_ListObjGetElements(interp, objv[2], &len, &clist) != TCL_OK) return TCL_ERROR;
    std::vector<std::vector<cv::Point>> contours;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** plist;
        if (Tcl_ListObjGetElements(interp, clist[i], &plen, &plist) != TCL_OK) continue;
        std::vector<cv::Point> pts;
        for (int j=0; j<plen; ++j) pts.push_back(parse_point(interp, plist[j]));
        contours.push_back(pts);
    }
    int contourIdx; Tcl_GetIntFromObj(interp, objv[3], &contourIdx);
    cv::Scalar color = parse_scalar(interp, objv[4]);
    int thickness = 1;
    if (objc == 6) Tcl_GetIntFromObj(interp, objv[5], &thickness);
    cv::drawContours(*mat, contours, contourIdx, color, thickness);
    return TCL_OK;
}

// opencv::drawChessboardCorners mat_handle patternSize corners patternWasFound
static int DrawChessboardCorners_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle patternSize corners patternWasFound");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    cv::Size patternSize = parse_point(interp, objv[2]);
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, objv[3], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point2f> corners;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, plist[i], &plen, &ptlist) != TCL_OK || plen != 2) continue;
        double x, y; Tcl_GetDoubleFromObj(interp, ptlist[0], &x); Tcl_GetDoubleFromObj(interp, ptlist[1], &y);
        corners.emplace_back(x, y);
    }
    int patternWasFound; Tcl_GetIntFromObj(interp, objv[4], &patternWasFound);
    cv::drawChessboardCorners(*mat, patternSize, corners, patternWasFound);
    return TCL_OK;
}

// opencv::drawKeypoints mat_handle keypoints out_mat_handle color [flags]
static int DrawKeypoints_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5 && objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle keypoints out_mat_handle color ?flags?");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    int len; Tcl_Obj** klist;
    if (Tcl_ListObjGetElements(interp, objv[2], &len, &klist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::KeyPoint> keypoints;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, klist[i], &plen, &ptlist) != TCL_OK || plen < 2) continue;
        double dx, dy, dsize = 1.0, dangle = -1.0, dresponse = 0.0; int octave = 0, class_id = -1;
        Tcl_GetDoubleFromObj(interp, ptlist[0], &dx);
        Tcl_GetDoubleFromObj(interp, ptlist[1], &dy);
        if (plen > 2) Tcl_GetDoubleFromObj(interp, ptlist[2], &dsize);
        if (plen > 3) Tcl_GetDoubleFromObj(interp, ptlist[3], &dangle);
        if (plen > 4) Tcl_GetDoubleFromObj(interp, ptlist[4], &dresponse);
        if (plen > 5) Tcl_GetIntFromObj(interp, ptlist[5], &octave);
        if (plen > 6) Tcl_GetIntFromObj(interp, ptlist[6], &class_id);
        keypoints.emplace_back(cv::KeyPoint((float)dx, (float)dy, (float)dsize, (float)dangle, (float)dresponse, octave, class_id));
    }
    auto out_mat = get_mat(Tcl_GetString(objv[3]));
    cv::Scalar color = parse_scalar(interp, objv[4]);
    int flags = 0;
    if (objc == 6) Tcl_GetIntFromObj(interp, objv[5], &flags);
    cv::drawKeypoints(*mat, keypoints, *out_mat, color, static_cast<cv::DrawMatchesFlags>(flags));
    return TCL_OK;
}

// opencv::drawMatches img1_handle keypoints1 img2_handle keypoints2 matches out_mat_handle color [flags]
static int DrawMatches_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 8 && objc != 9) {
        Tcl_WrongNumArgs(interp, 1, objv, "img1_handle keypoints1 img2_handle keypoints2 matches out_mat_handle color ?flags?");
        return TCL_ERROR;
    }
    auto img1 = get_mat(Tcl_GetString(objv[1]));
    int len1; Tcl_Obj** klist1;
    if (Tcl_ListObjGetElements(interp, objv[2], &len1, &klist1) != TCL_OK) return TCL_ERROR;
    std::vector<cv::KeyPoint> keypoints1;
    for (int i=0; i<len1; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, klist1[i], &plen, &ptlist) != TCL_OK || plen < 2) continue;
        double dx, dy, dsize = 1.0, dangle = -1.0, dresponse = 0.0; int octave = 0, class_id = -1;
        Tcl_GetDoubleFromObj(interp, ptlist[0], &dx);
        Tcl_GetDoubleFromObj(interp, ptlist[1], &dy);
        if (plen > 2) Tcl_GetDoubleFromObj(interp, ptlist[2], &dsize);
        if (plen > 3) Tcl_GetDoubleFromObj(interp, ptlist[3], &dangle);
        if (plen > 4) Tcl_GetDoubleFromObj(interp, ptlist[4], &dresponse);
        if (plen > 5) Tcl_GetIntFromObj(interp, ptlist[5], &octave);
        if (plen > 6) Tcl_GetIntFromObj(interp, ptlist[6], &class_id);
        keypoints1.emplace_back(cv::KeyPoint((float)dx, (float)dy, (float)dsize, (float)dangle, (float)dresponse, octave, class_id));
    }
    auto img2 = get_mat(Tcl_GetString(objv[3]));
    int len2; Tcl_Obj** klist2;
    if (Tcl_ListObjGetElements(interp, objv[4], &len2, &klist2) != TCL_OK) return TCL_ERROR;
    std::vector<cv::KeyPoint> keypoints2;
    for (int i=0; i<len2; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, klist2[i], &plen, &ptlist) != TCL_OK || plen < 2) continue;
        double dx, dy, dsize = 1.0, dangle = -1.0, dresponse = 0.0; int octave = 0, class_id = -1;
        Tcl_GetDoubleFromObj(interp, ptlist[0], &dx);
        Tcl_GetDoubleFromObj(interp, ptlist[1], &dy);
        if (plen > 2) Tcl_GetDoubleFromObj(interp, ptlist[2], &dsize);
        if (plen > 3) Tcl_GetDoubleFromObj(interp, ptlist[3], &dangle);
        if (plen > 4) Tcl_GetDoubleFromObj(interp, ptlist[4], &dresponse);
        if (plen > 5) Tcl_GetIntFromObj(interp, ptlist[5], &octave);
        if (plen > 6) Tcl_GetIntFromObj(interp, ptlist[6], &class_id);
        keypoints2.emplace_back(cv::KeyPoint((float)dx, (float)dy, (float)dsize, (float)dangle, (float)dresponse, octave, class_id));
    }
    int mlen; Tcl_Obj** mlist;
    if (Tcl_ListObjGetElements(interp, objv[5], &mlen, &mlist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::DMatch> matches;
    for (int i=0; i<mlen; ++i) {
        int plen; Tcl_Obj** elist;
        if (Tcl_ListObjGetElements(interp, mlist[i], &plen, &elist) != TCL_OK || plen < 2) continue;
        int queryIdx, trainIdx; double ddistance = 0.0;
        Tcl_GetIntFromObj(interp, elist[0], &queryIdx);
        Tcl_GetIntFromObj(interp, elist[1], &trainIdx);
        if (plen > 2) Tcl_GetDoubleFromObj(interp, elist[2], &ddistance);
        matches.emplace_back(queryIdx, trainIdx, (float)ddistance);
    }
    auto out_mat = get_mat(Tcl_GetString(objv[6]));
    cv::Scalar color = parse_scalar(interp, objv[7]);
    int flags = 2;
    if (objc == 9) Tcl_GetIntFromObj(interp, objv[8], &flags);
    cv::drawMatches(*img1, keypoints1, *img2, keypoints2, matches, *out_mat, color, color, std::vector<char>(), static_cast<cv::DrawMatchesFlags>(flags));
    return TCL_OK;
}
// Registration
void RegisterDrawingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::line", Line_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::rectangle", Rectangle_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::circle", Circle_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ellipse", Ellipse_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::putText", PutText_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::polylines", Polylines_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fillPoly", FillPoly_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawMarker", DrawMarker_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::arrowedLine", ArrowedLine_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fillConvexPoly", FillConvexPoly_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawContours", DrawContours_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawChessboardCorners", DrawChessboardCorners_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawKeypoints", DrawKeypoints_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawMatches", DrawMatches_Cmd, nullptr, nullptr);
} 