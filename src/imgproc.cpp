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

// opencv::blur src ksizeX ksizeY
static int Blur_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) { Tcl_WrongNumArgs(interp, 1, objv, "src ksizeX ksizeY"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int kx, ky; if (Tcl_GetIntFromObj(interp, objv[2], &kx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &ky) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::blur(*src, *mat, cv::Size(kx, ky));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::GaussianBlur src ksizeX ksizeY sigmaX
static int GaussianBlur_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5) { Tcl_WrongNumArgs(interp, 1, objv, "src ksizeX ksizeY sigmaX"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int kx, ky; double sigmaX;
    if (Tcl_GetIntFromObj(interp, objv[2], &kx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &ky) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[4], &sigmaX) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::GaussianBlur(*src, *mat, cv::Size(kx, ky), sigmaX);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::medianBlur src ksize
static int MedianBlur_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) { Tcl_WrongNumArgs(interp, 1, objv, "src ksize"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int ksize; if (Tcl_GetIntFromObj(interp, objv[2], &ksize) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::medianBlur(*src, *mat, ksize);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::erode src kernelSize
static int Erode_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) { Tcl_WrongNumArgs(interp, 1, objv, "src kernelSize"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int ksize; if (Tcl_GetIntFromObj(interp, objv[2], &ksize) != TCL_OK) return TCL_ERROR;
    auto kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(ksize, ksize));
    auto mat = std::make_shared<cv::Mat>();
    cv::erode(*src, *mat, kernel);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::dilate src kernelSize
static int Dilate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) { Tcl_WrongNumArgs(interp, 1, objv, "src kernelSize"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int ksize; if (Tcl_GetIntFromObj(interp, objv[2], &ksize) != TCL_OK) return TCL_ERROR;
    auto kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(ksize, ksize));
    auto mat = std::make_shared<cv::Mat>();
    cv::dilate(*src, *mat, kernel);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::morphologyEx src op kernelSize
static int MorphologyEx_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) { Tcl_WrongNumArgs(interp, 1, objv, "src op kernelSize"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int op, ksize; if (Tcl_GetIntFromObj(interp, objv[2], &op) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &ksize) != TCL_OK) return TCL_ERROR;
    auto kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(ksize, ksize));
    auto mat = std::make_shared<cv::Mat>();
    cv::morphologyEx(*src, *mat, op, kernel);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::threshold src thresh maxval type
static int Threshold_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5) { Tcl_WrongNumArgs(interp, 1, objv, "src thresh maxval type"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    double thresh, maxval; int type;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &thresh) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &maxval) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::threshold(*src, *mat, thresh, maxval, type);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::adaptiveThreshold src maxval adaptiveMethod thresholdType blockSize C
static int AdaptiveThreshold_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 7) { Tcl_WrongNumArgs(interp, 1, objv, "src maxval adaptiveMethod thresholdType blockSize C"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    double maxval, C; int adaptiveMethod, thresholdType, blockSize;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &maxval) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &adaptiveMethod) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &thresholdType) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[5], &blockSize) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[6], &C) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::adaptiveThreshold(*src, *mat, maxval, adaptiveMethod, thresholdType, blockSize, C);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Canny src threshold1 threshold2
static int Canny_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) { Tcl_WrongNumArgs(interp, 1, objv, "src threshold1 threshold2"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    double t1, t2;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &t1) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &t2) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Canny(*src, *mat, t1, t2);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Sobel src ddepth dx dy ksize
static int Sobel_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 6) { Tcl_WrongNumArgs(interp, 1, objv, "src ddepth dx dy ksize"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int ddepth, dx, dy, ksize;
    if (Tcl_GetIntFromObj(interp, objv[2], &ddepth) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &dx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &dy) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[5], &ksize) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Sobel(*src, *mat, ddepth, dx, dy, ksize);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Laplacian src ddepth ksize
static int Laplacian_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) { Tcl_WrongNumArgs(interp, 1, objv, "src ddepth ksize"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int ddepth, ksize;
    if (Tcl_GetIntFromObj(interp, objv[2], &ddepth) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &ksize) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Laplacian(*src, *mat, ddepth, ksize);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::Scharr src ddepth dx dy
static int Scharr_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5) { Tcl_WrongNumArgs(interp, 1, objv, "src ddepth dx dy"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int ddepth, dx, dy;
    if (Tcl_GetIntFromObj(interp, objv[2], &ddepth) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &dx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &dy) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::Scharr(*src, *mat, ddepth, dx, dy);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::equalizeHist src
static int EqualizeHist_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) { Tcl_WrongNumArgs(interp, 1, objv, "src"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    auto mat = std::make_shared<cv::Mat>();
    cv::equalizeHist(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::cvtColor src code
static int CvtColor_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) { Tcl_WrongNumArgs(interp, 1, objv, "src code"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    int code; if (Tcl_GetIntFromObj(interp, objv[2], &code) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::cvtColor(*src, *mat, code);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::resize src size
static int Resize_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) { Tcl_WrongNumArgs(interp, 1, objv, "src size"); return TCL_ERROR; }
    auto src = get_mat(Tcl_GetString(objv[1]));
    cv::Size size = parse_size(interp, objv[2]);
    auto mat = std::make_shared<cv::Mat>();
    cv::resize(*src, *mat, size);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// warpAffine: opencv::warpAffine src M dsize
static int WarpAffine_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src M dsize");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    auto M = get_mat(Tcl_GetString(objv[2]));
    cv::Size dsize = parse_size(interp, objv[3]);
    auto dst = std::make_shared<cv::Mat>();
    cv::warpAffine(*src, *dst, *M, dsize);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// warpPerspective: opencv::warpPerspective src M dsize
static int WarpPerspective_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src M dsize");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    auto M = get_mat(Tcl_GetString(objv[2]));
    cv::Size dsize = parse_size(interp, objv[3]);
    auto dst = std::make_shared<cv::Mat>();
    cv::warpPerspective(*src, *dst, *M, dsize);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// getAffineTransform: opencv::getAffineTransform srcPoints dstPoints
static int GetAffineTransform_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "srcPoints dstPoints");
        return TCL_ERROR;
    }
    int len1, len2; Tcl_Obj **elems1, **elems2;
    if (Tcl_ListObjGetElements(interp, objv[1], &len1, &elems1) != TCL_OK || len1 != 3) return TCL_ERROR;
    if (Tcl_ListObjGetElements(interp, objv[2], &len2, &elems2) != TCL_OK || len2 != 3) return TCL_ERROR;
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
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "srcPoints dstPoints");
        return TCL_ERROR;
    }
    int len1, len2; Tcl_Obj **elems1, **elems2;
    if (Tcl_ListObjGetElements(interp, objv[1], &len1, &elems1) != TCL_OK || len1 != 4) return TCL_ERROR;
    if (Tcl_ListObjGetElements(interp, objv[2], &len2, &elems2) != TCL_OK || len2 != 4) return TCL_ERROR;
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
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "center angle scale");
        return TCL_ERROR;
    }
    cv::Point2f center = parse_point(interp, objv[1]);
    double angle, scale;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &angle) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &scale) != TCL_OK) return TCL_ERROR;
    cv::Mat M = cv::getRotationMatrix2D(center, angle, scale);
    auto mat = std::make_shared<cv::Mat>(M);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// Registration
void RegisterImgprocCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::blur", Blur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::GaussianBlur", GaussianBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::medianBlur", MedianBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::erode", Erode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dilate", Dilate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::morphologyEx", MorphologyEx_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::threshold", Threshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::adaptiveThreshold", AdaptiveThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::Canny", Canny_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::Sobel", Sobel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::Laplacian", Laplacian_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::Scharr", Scharr_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::equalizeHist", EqualizeHist_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::cvtColor", CvtColor_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::resize", Resize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::warpAffine", WarpAffine_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::warpPerspective", WarpPerspective_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::getAffineTransform", GetAffineTransform_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::getPerspectiveTransform", GetPerspectiveTransform_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::getRotationMatrix2D", GetRotationMatrix2D_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::remap", Remap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::filter2D", Filter2D_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::sepFilter2D", SepFilter2D_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::boxFilter", BoxFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bilateralFilter", BilateralFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::pyrUp", PyrUp_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::pyrDown", PyrDown_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::findContours", FindContours_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::moments", Moments_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::HoughLines", HoughLines_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::matchTemplate", MatchTemplate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::connectedComponents", ConnectedComponents_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::drawContours", DrawContours_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::approxPolyDP", ApproxPolyDP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::arcLength", ArcLength_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::boundingRect", BoundingRect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::HuMoments", HuMoments_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::minEnclosingCircle", MinEnclosingCircle_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fitEllipse", FitEllipse_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::HoughCircles", HoughCircles_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fitLine", FitLine_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::convexHull", ConvexHull_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::HoughLinesP", HoughLinesP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::pointPolygonTest", PointPolygonTest_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::connectedComponentsWithStats", ConnectedComponentsWithStats_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::findNonZero", FindNonZero_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::grabCut", GrabCut_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::floodFill", FloodFill_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::convexityDefects", ConvexityDefects_Cmd, nullptr, nullptr);
} 