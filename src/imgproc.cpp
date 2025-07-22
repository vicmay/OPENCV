#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <vector>
#include <string>
#include "opencv_tcl.h"

// Add stubs for missing _Cmd functions as regular C++ functions after includes:
int Remap_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int Filter2D_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int SepFilter2D_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int BoxFilter_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int BilateralFilter_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int PyrUp_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int PyrDown_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int FindContours_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int Moments_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int HoughLines_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int MatchTemplate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int ConnectedComponents_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int DrawContours_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int ApproxPolyDP_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int ArcLength_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int BoundingRect_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int HuMoments_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int MinEnclosingCircle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int FitEllipse_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int HoughCircles_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int FitLine_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int ConvexHull_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int HoughLinesP_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int PointPolygonTest_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int ConnectedComponentsWithStats_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int FindNonZero_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int GrabCut_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int FloodFill_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int ConvexityDefects_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }

using namespace opencv_tcl;

// Helper: parse int/double list to cv::Size, cv::Point, cv::Scalar, etc.
static cv::Size parse_size(Tcl_Interp* interp, Tcl_Obj* obj) {
    int len; Tcl_Obj** elems;
    if (Tcl_ListObjGetElements(interp, obj, &len, &elems) != TCL_OK || len != 2) return cv::Size();
    int w, h; Tcl_GetIntFromObj(interp, elems[0], &h); Tcl_GetIntFromObj(interp, elems[1], &w); return cv::Size(w, h);
}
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

// opencv::blur src ksizeX ksizeY
static int Blur_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int kx, ky; if (Tcl_GetIntFromObj(interp, args["-ksizeX"], &kx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksizeY"], &ky) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::blur(*src, *mat, cv::Size(kx, ky));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::GaussianBlur src ksizeX ksizeY sigmaX
static int GaussianBlur_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int kx, ky; double sigmaX;
    if (Tcl_GetIntFromObj(interp, args["-ksizeX"], &kx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksizeY"], &ky) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-sigmaX"], &sigmaX) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::GaussianBlur(*src, *mat, cv::Size(kx, ky), sigmaX);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::medianBlur src ksize
static int MedianBlur_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int ksize; if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::medianBlur(*src, *mat, ksize);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::erode src kernelSize
static int Erode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int ksize; if (Tcl_GetIntFromObj(interp, args["-kernelSize"], &ksize) != TCL_OK) return TCL_ERROR;
    auto kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(ksize, ksize));
    auto mat = std::make_shared<cv::Mat>();
    cv::erode(*src, *mat, kernel);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::dilate src kernelSize
static int Dilate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int ksize; if (Tcl_GetIntFromObj(interp, args["-kernelSize"], &ksize) != TCL_OK) return TCL_ERROR;
    auto kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(ksize, ksize));
    auto mat = std::make_shared<cv::Mat>();
    cv::dilate(*src, *mat, kernel);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::morphologyEx src op kernelSize
static int MorphologyEx_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int op, ksize; if (Tcl_GetIntFromObj(interp, args["-op"], &op) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-kernelSize"], &ksize) != TCL_OK) return TCL_ERROR;
    auto kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(ksize, ksize));
    auto mat = std::make_shared<cv::Mat>();
    cv::morphologyEx(*src, *mat, op, kernel);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::threshold src thresh maxval type
static int Threshold_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    double thresh, maxval; int type;
    if (Tcl_GetDoubleFromObj(interp, args["-thresh"], &thresh) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-maxval"], &maxval) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-type"], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::threshold(*src, *mat, thresh, maxval, type);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::adaptiveThreshold src maxval adaptiveMethod thresholdType blockSize C
static int AdaptiveThreshold_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    double maxval, C; int adaptiveMethod, thresholdType, blockSize;
    if (Tcl_GetDoubleFromObj(interp, args["-maxval"], &maxval) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-adaptiveMethod"], &adaptiveMethod) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-thresholdType"], &thresholdType) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-blockSize"], &blockSize) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-C"], &C) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::adaptiveThreshold(*src, *mat, maxval, adaptiveMethod, thresholdType, blockSize, C);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Canny src threshold1 threshold2
static int Canny_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    double t1, t2;
    if (Tcl_GetDoubleFromObj(interp, args["-threshold1"], &t1) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-threshold2"], &t2) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Canny(*src, *mat, t1, t2);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Sobel src ddepth dx dy ksize
static int Sobel_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int ddepth, dx, dy, ksize;
    if (Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-dx"], &dx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-dy"], &dy) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Sobel(*src, *mat, ddepth, dx, dy, ksize);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Laplacian src ddepth ksize
static int Laplacian_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int ddepth, ksize;
    if (Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Laplacian(*src, *mat, ddepth, ksize);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Scharr src ddepth dx dy
static int Scharr_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int ddepth, dx, dy;
    if (Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-dx"], &dx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-dy"], &dy) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Scharr(*src, *mat, ddepth, dx, dy);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::equalizeHist src
static int EqualizeHist_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto mat = std::make_shared<cv::Mat>();
    cv::equalizeHist(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::cvtColor src code
static int CvtColor_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int code; if (Tcl_GetIntFromObj(interp, args["-code"], &code) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::cvtColor(*src, *mat, code);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::resize src size
static int Resize_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    cv::Size size = parse_size(interp, args["-size"]);
    auto mat = std::make_shared<cv::Mat>();
    cv::resize(*src, *mat, size);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// warpAffine: opencv::warpAffine src M dsize
static int WarpAffine_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto M = get_mat(Tcl_GetString(args["-M"]));
    cv::Size dsize = parse_size(interp, args["-dsize"]);
    auto dst = std::make_shared<cv::Mat>();
    cv::warpAffine(*src, *dst, *M, dsize);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// warpPerspective: opencv::warpPerspective src M dsize
static int WarpPerspective_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto M = get_mat(Tcl_GetString(args["-M"]));
    cv::Size dsize = parse_size(interp, args["-dsize"]);
    auto dst = std::make_shared<cv::Mat>();
    cv::warpPerspective(*src, *dst, *M, dsize);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// getAffineTransform: opencv::getAffineTransform srcPoints dstPoints
static int GetAffineTransform_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    int len1, len2; Tcl_Obj **elems1, **elems2;
    if (Tcl_ListObjGetElements(interp, args["-srcPoints"], &len1, &elems1) != TCL_OK || len1 != 3) return TCL_ERROR;
    if (Tcl_ListObjGetElements(interp, args["-dstPoints"], &len2, &elems2) != TCL_OK || len2 != 3) return TCL_ERROR;
    std::vector<cv::Point2f> src, dst;
    for (int i = 0; i < 3; ++i) src.push_back(parse_point(interp, elems1[i]));
    for (int i = 0; i < 3; ++i) dst.push_back(parse_point(interp, elems2[i]));
    cv::Mat M = cv::getAffineTransform(src, dst);
    auto mat = std::make_shared<cv::Mat>(M);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// getPerspectiveTransform: opencv::getPerspectiveTransform srcPoints dstPoints
static int GetPerspectiveTransform_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    int len1, len2; Tcl_Obj **elems1, **elems2;
    if (Tcl_ListObjGetElements(interp, args["-srcPoints"], &len1, &elems1) != TCL_OK || len1 != 4) return TCL_ERROR;
    if (Tcl_ListObjGetElements(interp, args["-dstPoints"], &len2, &elems2) != TCL_OK || len2 != 4) return TCL_ERROR;
    std::vector<cv::Point2f> src, dst;
    for (int i = 0; i < 4; ++i) src.push_back(parse_point(interp, elems1[i]));
    for (int i = 0; i < 4; ++i) dst.push_back(parse_point(interp, elems2[i]));
    cv::Mat M = cv::getPerspectiveTransform(src, dst);
    auto mat = std::make_shared<cv::Mat>(M);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// getRotationMatrix2D: opencv::getRotationMatrix2D center angle scale
static int GetRotationMatrix2D_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    cv::Point2f center = parse_point(interp, args["-center"]);
    double angle, scale;
    if (Tcl_GetDoubleFromObj(interp, args["-angle"], &angle) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-scale"], &scale) != TCL_OK) return TCL_ERROR;
    cv::Mat M = cv::getRotationMatrix2D(center, angle, scale);
    auto mat = std::make_shared<cv::Mat>(M);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// Registration
void RegisterImgprocCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::imgproc::blur", Blur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::GaussianBlur", GaussianBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::medianBlur", MedianBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::erode", Erode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::dilate", Dilate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::morphologyEx", MorphologyEx_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::threshold", Threshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::adaptiveThreshold", AdaptiveThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::Canny", Canny_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::Sobel", Sobel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::Laplacian", Laplacian_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::Scharr", Scharr_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::equalizeHist", EqualizeHist_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::cvtColor", CvtColor_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::resize", Resize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::warpAffine", WarpAffine_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::warpPerspective", WarpPerspective_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::getAffineTransform", GetAffineTransform_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::getPerspectiveTransform", GetPerspectiveTransform_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::getRotationMatrix2D", GetRotationMatrix2D_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::remap", Remap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::filter2D", Filter2D_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::sepFilter2D", SepFilter2D_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::boxFilter", BoxFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::bilateralFilter", BilateralFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::pyrUp", PyrUp_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::pyrDown", PyrDown_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::findContours", FindContours_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::moments", Moments_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::HoughLines", HoughLines_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::matchTemplate", MatchTemplate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::connectedComponents", ConnectedComponents_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::drawContours", DrawContours_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::approxPolyDP", ApproxPolyDP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::arcLength", ArcLength_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::boundingRect", BoundingRect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::HuMoments", HuMoments_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::minEnclosingCircle", MinEnclosingCircle_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::fitEllipse", FitEllipse_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::HoughCircles", HoughCircles_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::fitLine", FitLine_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::convexHull", ConvexHull_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::HoughLinesP", HoughLinesP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::pointPolygonTest", PointPolygonTest_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::connectedComponentsWithStats", ConnectedComponentsWithStats_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::findNonZero", FindNonZero_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::grabCut", GrabCut_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::floodFill", FloodFill_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::imgproc::convexityDefects", ConvexityDefects_Cmd, nullptr, nullptr);
} 