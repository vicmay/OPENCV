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

// opencv::line mat_handle pt1 pt2 color [thickness]
static int Line_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-pt1")) { Tcl_SetResult(interp, (char*)"Missing required argument: -pt1", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-pt2")) { Tcl_SetResult(interp, (char*)"Missing required argument: -pt2", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    cv::Point pt1 = parse_point(interp, args["-pt1"]);
    cv::Point pt2 = parse_point(interp, args["-pt2"]);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::line(*mat, pt1, pt2, color, thickness);
    return TCL_OK;
}
// opencv::rectangle mat_handle pt1 pt2 color [thickness]
static int Rectangle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-pt1")) { Tcl_SetResult(interp, (char*)"Missing required argument: -pt1", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-pt2")) { Tcl_SetResult(interp, (char*)"Missing required argument: -pt2", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    cv::Point pt1 = parse_point(interp, args["-pt1"]);
    cv::Point pt2 = parse_point(interp, args["-pt2"]);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::rectangle(*mat, pt1, pt2, color, thickness);
    return TCL_OK;
}
// opencv::circle mat_handle center radius color [thickness]
static int Circle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-center")) { Tcl_SetResult(interp, (char*)"Missing required argument: -center", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-radius")) { Tcl_SetResult(interp, (char*)"Missing required argument: -radius", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    cv::Point center = parse_point(interp, args["-center"]);
    int radius; Tcl_GetIntFromObj(interp, args["-radius"], &radius);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::circle(*mat, center, radius, color, thickness);
    return TCL_OK;
}
// opencv::ellipse mat_handle center axes angle startAngle endAngle color [thickness]
static int Ellipse_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-center")) { Tcl_SetResult(interp, (char*)"Missing required argument: -center", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-axes")) { Tcl_SetResult(interp, (char*)"Missing required argument: -axes", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-angle")) { Tcl_SetResult(interp, (char*)"Missing required argument: -angle", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-startAngle")) { Tcl_SetResult(interp, (char*)"Missing required argument: -startAngle", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-endAngle")) { Tcl_SetResult(interp, (char*)"Missing required argument: -endAngle", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    cv::Point center = parse_point(interp, args["-center"]);
    cv::Size axes = parse_point(interp, args["-axes"]);
    double angle, startAngle, endAngle;
    Tcl_GetDoubleFromObj(interp, args["-angle"], &angle);
    Tcl_GetDoubleFromObj(interp, args["-startAngle"], &startAngle);
    Tcl_GetDoubleFromObj(interp, args["-endAngle"], &endAngle);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::ellipse(*mat, center, axes, angle, startAngle, endAngle, color, thickness);
    return TCL_OK;
}
// opencv::putText mat_handle text org font scale color [thickness]
static int PutText_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-text")) { Tcl_SetResult(interp, (char*)"Missing required argument: -text", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-org")) { Tcl_SetResult(interp, (char*)"Missing required argument: -org", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-font")) { Tcl_SetResult(interp, (char*)"Missing required argument: -font", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-scale")) { Tcl_SetResult(interp, (char*)"Missing required argument: -scale", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    const char* text = Tcl_GetString(args["-text"]);
    cv::Point org = parse_point(interp, args["-org"]);
    int font; double scale;
    Tcl_GetIntFromObj(interp, args["-font"], &font);
    Tcl_GetDoubleFromObj(interp, args["-scale"], &scale);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::putText(*mat, text, org, font, scale, color, thickness);
    return TCL_OK;
}
// opencv::polylines mat_handle points isClosed color [thickness]
static int Polylines_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-points")) { Tcl_SetResult(interp, (char*)"Missing required argument: -points", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-isClosed")) { Tcl_SetResult(interp, (char*)"Missing required argument: -isClosed", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, args["-points"], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point> pts;
    for (int i=0; i<len; ++i) pts.push_back(parse_point(interp, plist[i]));
    std::vector<std::vector<cv::Point>> ptsarr = {pts};
    int isClosed; Tcl_GetIntFromObj(interp, args["-isClosed"], &isClosed);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::polylines(*mat, ptsarr, isClosed, color, thickness);
    return TCL_OK;
}
// opencv::fillPoly mat_handle points color
static int FillPoly_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-points")) { Tcl_SetResult(interp, (char*)"Missing required argument: -points", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, args["-points"], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<std::vector<cv::Point>> ptsarr;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, plist[i], &plen, &ptlist) != TCL_OK) continue;
        std::vector<cv::Point> pts;
        for (int j=0; j<plen; ++j) pts.push_back(parse_point(interp, ptlist[j]));
        ptsarr.push_back(pts);
    }
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    cv::fillPoly(*mat, ptsarr, color);
    return TCL_OK;
}
// opencv::drawMarker mat_handle position color [markerType size thickness]
static int DrawMarker_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-position")) { Tcl_SetResult(interp, (char*)"Missing required argument: -position", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    cv::Point pos = parse_point(interp, args["-position"]);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int markerType = cv::MARKER_CROSS, size = 20, thickness = 1;
    if (args.count("-markerType")) Tcl_GetIntFromObj(interp, args["-markerType"], &markerType);
    if (args.count("-size")) Tcl_GetIntFromObj(interp, args["-size"], &size);
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::drawMarker(*mat, pos, color, markerType, size, thickness);
    return TCL_OK;
}
// opencv::arrowedLine mat_handle pt1 pt2 color [thickness]
static int ArrowedLine_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-pt1")) { Tcl_SetResult(interp, (char*)"Missing required argument: -pt1", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-pt2")) { Tcl_SetResult(interp, (char*)"Missing required argument: -pt2", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    cv::Point pt1 = parse_point(interp, args["-pt1"]);
    cv::Point pt2 = parse_point(interp, args["-pt2"]);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::arrowedLine(*mat, pt1, pt2, color, thickness);
    return TCL_OK;
}
// opencv::fillConvexPoly mat_handle points color
static int FillConvexPoly_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-points")) { Tcl_SetResult(interp, (char*)"Missing required argument: -points", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, args["-points"], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point> pts;
    for (int i=0; i<len; ++i) pts.push_back(parse_point(interp, plist[i]));
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    cv::fillConvexPoly(*mat, pts, color);
    return TCL_OK;
}

// opencv::drawContours mat_handle contours contourIdx color [thickness]
static int DrawContours_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-contours")) { Tcl_SetResult(interp, (char*)"Missing required argument: -contours", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-contourIdx")) { Tcl_SetResult(interp, (char*)"Missing required argument: -contourIdx", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    int len; Tcl_Obj** clist;
    if (Tcl_ListObjGetElements(interp, args["-contours"], &len, &clist) != TCL_OK) return TCL_ERROR;
    std::vector<std::vector<cv::Point>> contours;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** plist;
        if (Tcl_ListObjGetElements(interp, clist[i], &plen, &plist) != TCL_OK) continue;
        std::vector<cv::Point> pts;
        for (int j=0; j<plen; ++j) pts.push_back(parse_point(interp, plist[j]));
        contours.push_back(pts);
    }
    int contourIdx; Tcl_GetIntFromObj(interp, args["-contourIdx"], &contourIdx);
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness = 1;
    if (args.count("-thickness")) Tcl_GetIntFromObj(interp, args["-thickness"], &thickness);
    cv::drawContours(*mat, contours, contourIdx, color, thickness);
    return TCL_OK;
}

// opencv::drawChessboardCorners mat_handle patternSize corners patternWasFound
static int DrawChessboardCorners_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-patternSize")) { Tcl_SetResult(interp, (char*)"Missing required argument: -patternSize", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-corners")) { Tcl_SetResult(interp, (char*)"Missing required argument: -corners", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-patternWasFound")) { Tcl_SetResult(interp, (char*)"Missing required argument: -patternWasFound", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    cv::Size patternSize = parse_point(interp, args["-patternSize"]);
    int len; Tcl_Obj** plist;
    if (Tcl_ListObjGetElements(interp, args["-corners"], &len, &plist) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point2f> corners;
    for (int i=0; i<len; ++i) {
        int plen; Tcl_Obj** ptlist;
        if (Tcl_ListObjGetElements(interp, plist[i], &plen, &ptlist) != TCL_OK || plen != 2) continue;
        double x, y; Tcl_GetDoubleFromObj(interp, ptlist[0], &x); Tcl_GetDoubleFromObj(interp, ptlist[1], &y);
        corners.emplace_back(x, y);
    }
    int patternWasFound; Tcl_GetIntFromObj(interp, args["-patternWasFound"], &patternWasFound);
    cv::drawChessboardCorners(*mat, patternSize, corners, patternWasFound);
    return TCL_OK;
}

// opencv::drawKeypoints mat_handle keypoints out_mat_handle color [flags]
static int DrawKeypoints_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-keypoints")) { Tcl_SetResult(interp, (char*)"Missing required argument: -keypoints", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-out_mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -out_mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    int len; Tcl_Obj** klist;
    if (Tcl_ListObjGetElements(interp, args["-keypoints"], &len, &klist) != TCL_OK) return TCL_ERROR;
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
    auto out_mat = get_mat(Tcl_GetString(args["-out_mat"]));
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int flags = 0;
    if (args.count("-flags")) Tcl_GetIntFromObj(interp, args["-flags"], &flags);
    cv::drawKeypoints(*mat, keypoints, *out_mat, color, static_cast<cv::DrawMatchesFlags>(flags));
    return TCL_OK;
}

// opencv::drawMatches img1_handle keypoints1 img2_handle keypoints2 matches out_mat_handle color [flags]
static int DrawMatches_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-img1")) { Tcl_SetResult(interp, (char*)"Missing required argument: -img1", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-keypoints1")) { Tcl_SetResult(interp, (char*)"Missing required argument: -keypoints1", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-img2")) { Tcl_SetResult(interp, (char*)"Missing required argument: -img2", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-keypoints2")) { Tcl_SetResult(interp, (char*)"Missing required argument: -keypoints2", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-matches")) { Tcl_SetResult(interp, (char*)"Missing required argument: -matches", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-out_mat")) { Tcl_SetResult(interp, (char*)"Missing required argument: -out_mat", TCL_STATIC); return TCL_ERROR; }
    if (!args.count("-color")) { Tcl_SetResult(interp, (char*)"Missing required argument: -color", TCL_STATIC); return TCL_ERROR; }
    auto img1 = get_mat(Tcl_GetString(args["-img1"]));
    int len1; Tcl_Obj** klist1;
    if (Tcl_ListObjGetElements(interp, args["-keypoints1"], &len1, &klist1) != TCL_OK) return TCL_ERROR;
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
    auto img2 = get_mat(Tcl_GetString(args["-img2"]));
    int len2; Tcl_Obj** klist2;
    if (Tcl_ListObjGetElements(interp, args["-keypoints2"], &len2, &klist2) != TCL_OK) return TCL_ERROR;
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
    if (Tcl_ListObjGetElements(interp, args["-matches"], &mlen, &mlist) != TCL_OK) return TCL_ERROR;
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
    auto out_mat = get_mat(Tcl_GetString(args["-out_mat"]));
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int flags = 2;
    if (args.count("-flags")) Tcl_GetIntFromObj(interp, args["-flags"], &flags);
    cv::drawMatches(*img1, keypoints1, *img2, keypoints2, matches, *out_mat, color, color, std::vector<char>(), static_cast<cv::DrawMatchesFlags>(flags));
    return TCL_OK;
}
// Registration
void RegisterDrawingCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::drawing::line", Line_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::rectangle", Rectangle_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::circle", Circle_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::ellipse", Ellipse_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::putText", PutText_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::polylines", Polylines_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::fillPoly", FillPoly_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::drawMarker", DrawMarker_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::arrowedLine", ArrowedLine_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::fillConvexPoly", FillConvexPoly_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::drawContours", DrawContours_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::drawChessboardCorners", DrawChessboardCorners_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::drawKeypoints", DrawKeypoints_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawing::drawMatches", DrawMatches_Cmd, nullptr, nullptr);
} 