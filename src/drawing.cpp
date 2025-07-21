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
} 