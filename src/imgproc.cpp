#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <vector>
#include <string>
#include "opencv_tcl.h"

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
    // Check for required arguments before parsing
    if (objc < 7) { // command + 3 named args (each as -name value)
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -ksizeX kx -ksizeY ky");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-ksizeX") || !args.count("-ksizeY")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -ksizeX, or -ksizeY", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 9) { // command + 4 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -ksizeX kx -ksizeY ky -sigmaX sigma");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-ksizeX") || !args.count("-ksizeY") || !args.count("-sigmaX")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -ksizeX, -ksizeY, or -sigmaX", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -ksize ksize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-ksize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src or -ksize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -kernelSize ksize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-kernelSize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src or -kernelSize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -kernelSize ksize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-kernelSize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src or -kernelSize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -op op -kernelSize ksize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-op") || !args.count("-kernelSize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -op, or -kernelSize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 9) { // command + 4 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -thresh thresh -maxval maxval -type type");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-thresh") || !args.count("-maxval") || !args.count("-type")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -thresh, -maxval, or -type", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 13) { // command + 6 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -maxval maxval -adaptiveMethod method -thresholdType type -blockSize size -C C");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-maxval") || !args.count("-adaptiveMethod") || !args.count("-thresholdType") || !args.count("-blockSize") || !args.count("-C")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -maxval, -adaptiveMethod, -thresholdType, -blockSize, or -C", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -threshold1 t1 -threshold2 t2");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-threshold1") || !args.count("-threshold2")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -threshold1, or -threshold2", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 11) { // command + 5 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -ddepth ddepth -dx dx -dy dy -ksize ksize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-ddepth") || !args.count("-dx") || !args.count("-dy") || !args.count("-ksize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -ddepth, -dx, -dy, or -ksize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -ddepth ddepth -ksize ksize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-ddepth") || !args.count("-ksize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -ddepth, or -ksize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 9) { // command + 4 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -ddepth ddepth -dx dx -dy dy");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-ddepth") || !args.count("-dx") || !args.count("-dy")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -ddepth, -dx, or -dy", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto mat = std::make_shared<cv::Mat>();
    cv::equalizeHist(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::cvtColor src code
static int CvtColor_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -code code");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-code")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src or -code", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -size size");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-size")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src or -size", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -M M -dsize dsize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-M") || !args.count("-dsize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -M, or -dsize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -M M -dsize dsize");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-M") || !args.count("-dsize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -M, or -dsize", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-srcPoints srcPoints -dstPoints dstPoints");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-srcPoints") || !args.count("-dstPoints")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -srcPoints or -dstPoints", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-srcPoints srcPoints -dstPoints dstPoints");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-srcPoints") || !args.count("-dstPoints")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -srcPoints or -dstPoints", TCL_STATIC);
        return TCL_ERROR;
    }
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
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-center center -angle angle -scale scale");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-center") || !args.count("-angle") || !args.count("-scale")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -center, -angle, or -scale", TCL_STATIC);
        return TCL_ERROR;
    }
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
// opencv::remap src map1 map2 interpolation
static int Remap_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 9) { // command + 4 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -map1 map1Mat -map2 map2Mat -interpolation interp");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-map1") || !args.count("-map2") || !args.count("-interpolation")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -map1, -map2, or -interpolation", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto map1 = get_mat(Tcl_GetString(args["-map1"]));
    auto map2 = get_mat(Tcl_GetString(args["-map2"]));
    int interpolation;
    if (Tcl_GetIntFromObj(interp, args["-interpolation"], &interpolation) != TCL_OK) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>();
    cv::remap(*src, *dst, *map1, *map2, interpolation);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::filter2D src kernel ddepth
static int Filter2D_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -kernel kernelMat -ddepth ddepth");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-kernel") || !args.count("-ddepth")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -kernel, or -ddepth", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto kernel = get_mat(Tcl_GetString(args["-kernel"]));
    int ddepth;
    if (Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth) != TCL_OK) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>();
    cv::filter2D(*src, *dst, ddepth, *kernel);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::sepFilter2D src kernelX kernelY ddepth
static int SepFilter2D_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 9) { // command + 4 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -kernelX kernelXMat -kernelY kernelYMat -ddepth ddepth");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-kernelX") || !args.count("-kernelY") || !args.count("-ddepth")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -kernelX, -kernelY, or -ddepth", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto kernelX = get_mat(Tcl_GetString(args["-kernelX"]));
    auto kernelY = get_mat(Tcl_GetString(args["-kernelY"]));
    int ddepth;
    if (Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth) != TCL_OK) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>();
    cv::sepFilter2D(*src, *dst, ddepth, *kernelX, *kernelY);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::boxFilter src ksizeX ksizeY
static int BoxFilter_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -ksizeX kx -ksizeY ky");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-ksizeX") || !args.count("-ksizeY")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -ksizeX, or -ksizeY", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int kx, ky; if (Tcl_GetIntFromObj(interp, args["-ksizeX"], &kx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksizeY"], &ky) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::boxFilter(*src, *mat, -1, cv::Size(kx, ky)); // -1 for default depth
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::bilateralFilter src d sigmaColor sigmaSpace
static int BilateralFilter_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 9) { // command + 4 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -d d -sigmaColor sigmaColor -sigmaSpace sigmaSpace");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-d") || !args.count("-sigmaColor") || !args.count("-sigmaSpace")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -d, -sigmaColor, or -sigmaSpace", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    int d; double sigmaColor, sigmaSpace;
    if (Tcl_GetIntFromObj(interp, args["-d"], &d) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-sigmaColor"], &sigmaColor) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-sigmaSpace"], &sigmaSpace) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bilateralFilter(*src, *mat, d, sigmaColor, sigmaSpace);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::pyrUp src
static int PyrUp_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto mat = std::make_shared<cv::Mat>();
    cv::pyrUp(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::pyrDown src
static int PyrDown_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto mat = std::make_shared<cv::Mat>();
    cv::pyrDown(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::findContours src
static int FindContours_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(*src, contours, hierarchy, cv::RETR_TREE, cv::CHAIN_APPROX_SIMPLE);
    // For now, just return the input handle (real implementation would serialize contours)
    auto handle = new_mat_handle(src);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::moments src
static int Moments_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    cv::Moments m = cv::moments(*src);
    // For now, just return the input handle (real implementation would serialize moments)
    auto handle = new_mat_handle(src);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::HoughLines src
static int HoughLines_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    std::vector<cv::Vec2f> lines;
    cv::HoughLines(*src, lines, 1, CV_PI/180, 100, 0, 0); // Default parameters
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& l : lines) {
        Tcl_Obj* pair = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, pair, Tcl_NewDoubleObj(l[0]));
        Tcl_ListObjAppendElement(interp, pair, Tcl_NewDoubleObj(l[1]));
        Tcl_ListObjAppendElement(interp, result, pair);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::matchTemplate src templ method
static int MatchTemplate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) { // command + 3 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -templ templMat -method method");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-templ") || !args.count("-method")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -templ, or -method", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto templ = get_mat(Tcl_GetString(args["-templ"]));
    int method;
    if (Tcl_GetIntFromObj(interp, args["-method"], &method) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::matchTemplate(*src, *templ, *mat, method);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::connectedComponents src
static int ConnectedComponents_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto labels = std::make_shared<cv::Mat>();
    cv::connectedComponents(*src, *labels);
    auto handle = new_mat_handle(labels);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::drawContours src contours hierarchy color thickness
static int DrawContours_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 11) { // command + 5 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -contours contoursMat -hierarchy hierarchyMat -color color -thickness thickness");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-contours") || !args.count("-hierarchy") || !args.count("-color") || !args.count("-thickness")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -contours, -hierarchy, -color, or -thickness", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    auto contours = get_mat(Tcl_GetString(args["-contours"]));
    auto hierarchy = get_mat(Tcl_GetString(args["-hierarchy"]));
    cv::Scalar color = parse_scalar(interp, args["-color"]);
    int thickness; if (Tcl_GetIntFromObj(interp, args["-thickness"], &thickness) != TCL_OK) return TCL_ERROR;
    cv::drawContours(*src, *contours, -1, color, thickness, 8, *hierarchy, 0);
    auto handle = new_mat_handle(src);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::approxPolyDP src contours epsilon
static int ApproxPolyDP_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) { // command + 2 named args
        Tcl_WrongNumArgs(interp, 1, objv, "-contours contoursMat -epsilon epsilon");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-contours") || !args.count("-epsilon")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -contours or -epsilon", TCL_STATIC);
        return TCL_ERROR;
    }
    auto contours = get_mat(Tcl_GetString(args["-contours"]));
    double epsilon;
    if (Tcl_GetDoubleFromObj(interp, args["-epsilon"], &epsilon) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Point> approx;
    cv::approxPolyDP(*contours, approx, epsilon, true);
    auto mat = std::make_shared<cv::Mat>(approx);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::arcLength contours
static int ArcLength_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-contours contoursMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-contours")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -contours", TCL_STATIC);
        return TCL_ERROR;
    }
    auto contours = get_mat(Tcl_GetString(args["-contours"]));
    double length = cv::arcLength(*contours, true); // true for closed contour
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(length));
    return TCL_OK;
}
// opencv::boundingRect src contours
static int BoundingRect_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-contours contoursMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-contours")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -contours", TCL_STATIC);
        return TCL_ERROR;
    }
    auto contours = get_mat(Tcl_GetString(args["-contours"]));
    cv::Rect rect = cv::boundingRect(*contours);
    auto mat = std::make_shared<cv::Mat>(1, 4, CV_32S);
    mat->at<int>(0,0) = rect.x;
    mat->at<int>(0,1) = rect.y;
    mat->at<int>(0,2) = rect.width;
    mat->at<int>(0,3) = rect.height;
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::HuMoments moments
static int HuMoments_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-moments momentsMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-moments")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -moments", TCL_STATIC);
        return TCL_ERROR;
    }
    auto momentsMat = get_mat(Tcl_GetString(args["-moments"]));
    if (!momentsMat || momentsMat->rows != 1 || momentsMat->cols != 7 || momentsMat->type() != CV_64F) {
        Tcl_SetResult(interp, (char*)"-moments must be a 1x7 CV_64F matrix", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Moments m;
    double* data = (double*)momentsMat->data;
    m.nu20 = data[0];
    m.nu11 = data[1];
    m.nu02 = data[2];
    m.nu30 = data[3];
    m.nu21 = data[4];
    m.nu12 = data[5];
    m.nu03 = data[6];
    double hu[7];
    cv::HuMoments(m, hu);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (int i = 0; i < 7; ++i) {
        Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(hu[i]));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::minEnclosingCircle points
static int MinEnclosingCircle_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-points pointsMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-points")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -points", TCL_STATIC);
        return TCL_ERROR;
    }
    auto pointsMat = get_mat(Tcl_GetString(args["-points"]));
    if (!pointsMat || (pointsMat->cols != 2 && pointsMat->rows != 2)) {
        Tcl_SetResult(interp, (char*)"-points must be a Nx2 or 2xN matrix", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point2f> points;
    if (pointsMat->type() == CV_32F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back(pointsMat->at<float>(i,0), pointsMat->at<float>(i,1));
        }
    } else if (pointsMat->type() == CV_64F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back((float)pointsMat->at<double>(i,0), (float)pointsMat->at<double>(i,1));
        }
    } else {
        Tcl_SetResult(interp, (char*)"-points must be CV_32F or CV_64F", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Point2f center;
    float radius;
    cv::minEnclosingCircle(points, center, radius);
    auto result = std::make_shared<cv::Mat>(1, 3, CV_32F);
    result->at<float>(0,0) = center.x;
    result->at<float>(0,1) = center.y;
    result->at<float>(0,2) = radius;
    auto handle = new_mat_handle(result);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::fitEllipse points
static int FitEllipse_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-points pointsMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-points")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -points", TCL_STATIC);
        return TCL_ERROR;
    }
    auto pointsMat = get_mat(Tcl_GetString(args["-points"]));
    if (!pointsMat || pointsMat->cols != 2) {
        Tcl_SetResult(interp, (char*)"-points must be a Nx2 matrix", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point2f> points;
    if (pointsMat->type() == CV_32F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back(pointsMat->at<float>(i,0), pointsMat->at<float>(i,1));
        }
    } else if (pointsMat->type() == CV_64F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back((float)pointsMat->at<double>(i,0), (float)pointsMat->at<double>(i,1));
        }
    } else {
        Tcl_SetResult(interp, (char*)"-points must be CV_32F or CV_64F", TCL_STATIC);
        return TCL_ERROR;
    }
    if (points.size() < 5) {
        Tcl_SetResult(interp, (char*)"fitEllipse requires at least 5 points", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::RotatedRect ellipse = cv::fitEllipse(points);
    auto result = std::make_shared<cv::Mat>(1, 5, CV_64F);
    result->at<double>(0,0) = ellipse.center.x;
    result->at<double>(0,1) = ellipse.center.y;
    result->at<double>(0,2) = ellipse.size.width;
    result->at<double>(0,3) = ellipse.size.height;
    result->at<double>(0,4) = ellipse.angle;
    auto handle = new_mat_handle(result);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::HoughCircles image method dp minDist ?param1? ?param2? ?minRadius? ?maxRadius?
static int HoughCircles_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) { // command + 4 required named args
        Tcl_WrongNumArgs(interp, 1, objv, "-image imageMat -method method -dp dp -minDist minDist ?-param1 val? ?-param2 val? ?-minRadius val? ?-maxRadius val?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-method") || !args.count("-dp") || !args.count("-minDist")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -image, -method, -dp, or -minDist", TCL_STATIC);
        return TCL_ERROR;
    }
    auto image = get_mat(Tcl_GetString(args["-image"]));
    int method = 0;
    if (Tcl_GetIntFromObj(interp, args["-method"], &method) != TCL_OK) return TCL_ERROR;
    double dp = 0.0;
    if (Tcl_GetDoubleFromObj(interp, args["-dp"], &dp) != TCL_OK) return TCL_ERROR;
    double minDist = 0.0;
    if (Tcl_GetDoubleFromObj(interp, args["-minDist"], &minDist) != TCL_OK) return TCL_ERROR;
    double param1 = 100.0;
    if (args.count("-param1")) Tcl_GetDoubleFromObj(interp, args["-param1"], &param1);
    double param2 = 100.0;
    if (args.count("-param2")) Tcl_GetDoubleFromObj(interp, args["-param2"], &param2);
    int minRadius = 0;
    if (args.count("-minRadius")) Tcl_GetIntFromObj(interp, args["-minRadius"], &minRadius);
    int maxRadius = 0;
    if (args.count("-maxRadius")) Tcl_GetIntFromObj(interp, args["-maxRadius"], &maxRadius);
    std::vector<cv::Vec3f> circles;
    cv::HoughCircles(*image, circles, method, dp, minDist, param1, param2, minRadius, maxRadius);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& c : circles) {
        Tcl_Obj* triplet = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, triplet, Tcl_NewDoubleObj(c[0]));
        Tcl_ListObjAppendElement(interp, triplet, Tcl_NewDoubleObj(c[1]));
        Tcl_ListObjAppendElement(interp, triplet, Tcl_NewDoubleObj(c[2]));
        Tcl_ListObjAppendElement(interp, result, triplet);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::fitLine points distType ?param? ?reps? ?aeps?
static int FitLine_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) { // command + 2 required named args
        Tcl_WrongNumArgs(interp, 1, objv, "-points pointsMat -distType distType ?-param val? ?-reps val? ?-aeps val?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-points") || !args.count("-distType")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -points or -distType", TCL_STATIC);
        return TCL_ERROR;
    }
    auto pointsMat = get_mat(Tcl_GetString(args["-points"]));
    if (!pointsMat || pointsMat->cols != 2) {
        Tcl_SetResult(interp, (char*)"-points must be a Nx2 matrix", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point2f> points;
    if (pointsMat->type() == CV_32F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back(pointsMat->at<float>(i,0), pointsMat->at<float>(i,1));
        }
    } else if (pointsMat->type() == CV_64F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back((float)pointsMat->at<double>(i,0), (float)pointsMat->at<double>(i,1));
        }
    } else {
        Tcl_SetResult(interp, (char*)"-points must be CV_32F or CV_64F", TCL_STATIC);
        return TCL_ERROR;
    }
    int distType = 0;
    if (Tcl_GetIntFromObj(interp, args["-distType"], &distType) != TCL_OK) return TCL_ERROR;
    double param = 0.0;
    if (args.count("-param")) Tcl_GetDoubleFromObj(interp, args["-param"], &param);
    double reps = 0.01;
    if (args.count("-reps")) Tcl_GetDoubleFromObj(interp, args["-reps"], &reps);
    double aeps = 0.01;
    if (args.count("-aeps")) Tcl_GetDoubleFromObj(interp, args["-aeps"], &aeps);
    cv::Vec4f line;
    cv::fitLine(points, line, distType, param, reps, aeps);
    auto result = std::make_shared<cv::Mat>(1, 4, CV_32F);
    for (int i = 0; i < 4; ++i) result->at<float>(0,i) = line[i];
    auto handle = new_mat_handle(result);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::convexHull points ?clockwise? ?returnPoints?
static int ConvexHull_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 required named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-points pointsMat ?-clockwise bool? ?-returnPoints bool?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-points")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -points", TCL_STATIC);
        return TCL_ERROR;
    }
    auto pointsMat = get_mat(Tcl_GetString(args["-points"]));
    if (!pointsMat || pointsMat->cols != 2) {
        Tcl_SetResult(interp, (char*)"-points must be a Nx2 matrix", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point2f> points;
    if (pointsMat->type() == CV_32F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back(pointsMat->at<float>(i,0), pointsMat->at<float>(i,1));
        }
    } else if (pointsMat->type() == CV_64F) {
        for (int i = 0; i < pointsMat->rows; ++i) {
            points.emplace_back((float)pointsMat->at<double>(i,0), (float)pointsMat->at<double>(i,1));
        }
    } else {
        Tcl_SetResult(interp, (char*)"-points must be CV_32F or CV_64F", TCL_STATIC);
        return TCL_ERROR;
    }
    bool clockwise = false;
    if (args.count("-clockwise")) {
        int b = 0;
        if (Tcl_GetBooleanFromObj(interp, args["-clockwise"], &b) != TCL_OK) return TCL_ERROR;
        clockwise = b != 0;
    }
    bool returnPoints = true;
    if (args.count("-returnPoints")) {
        int b = 1;
        if (Tcl_GetBooleanFromObj(interp, args["-returnPoints"], &b) != TCL_OK) return TCL_ERROR;
        returnPoints = b != 0;
    }
    if (returnPoints) {
        std::vector<cv::Point2f> hull;
        cv::convexHull(points, hull, clockwise, true);
        auto result = std::make_shared<cv::Mat>((int)hull.size(), 2, CV_32F);
        for (size_t i = 0; i < hull.size(); ++i) {
            result->at<float>((int)i,0) = hull[i].x;
            result->at<float>((int)i,1) = hull[i].y;
        }
        auto handle = new_mat_handle(result);
        Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
        return TCL_OK;
    } else {
        std::vector<int> hullIdx;
        cv::convexHull(points, hullIdx, clockwise, false);
        auto result = std::make_shared<cv::Mat>((int)hullIdx.size(), 1, CV_32S);
        for (size_t i = 0; i < hullIdx.size(); ++i) {
            result->at<int>((int)i,0) = hullIdx[i];
        }
        auto handle = new_mat_handle(result);
        Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
        return TCL_OK;
    }
}
// opencv::HoughLinesP src rho theta threshold ?minLineLength? ?maxLineGap?
static int HoughLinesP_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) { // command + 3 required named args
        Tcl_WrongNumArgs(interp, 1, objv, "-src srcMat -rho rho -theta theta -threshold threshold ?-minLineLength val? ?-maxLineGap val?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-rho") || !args.count("-theta") || !args.count("-threshold")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -src, -rho, -theta, or -threshold", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    double rho = 1.0;
    if (Tcl_GetDoubleFromObj(interp, args["-rho"], &rho) != TCL_OK) return TCL_ERROR;
    double theta = CV_PI/180;
    if (Tcl_GetDoubleFromObj(interp, args["-theta"], &theta) != TCL_OK) return TCL_ERROR;
    int threshold = 50;
    if (Tcl_GetIntFromObj(interp, args["-threshold"], &threshold) != TCL_OK) return TCL_ERROR;
    double minLineLength = 0.0;
    if (args.count("-minLineLength")) Tcl_GetDoubleFromObj(interp, args["-minLineLength"], &minLineLength);
    double maxLineGap = 0.0;
    if (args.count("-maxLineGap")) Tcl_GetDoubleFromObj(interp, args["-maxLineGap"], &maxLineGap);
    std::vector<cv::Vec4i> lines;
    cv::HoughLinesP(*src, lines, rho, theta, threshold, minLineLength, maxLineGap);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& l : lines) {
        Tcl_Obj* quad = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, quad, Tcl_NewIntObj(l[0]));
        Tcl_ListObjAppendElement(interp, quad, Tcl_NewIntObj(l[1]));
        Tcl_ListObjAppendElement(interp, quad, Tcl_NewIntObj(l[2]));
        Tcl_ListObjAppendElement(interp, quad, Tcl_NewIntObj(l[3]));
        Tcl_ListObjAppendElement(interp, result, quad);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::pointPolygonTest contour pt ?measureDist?
static int PointPolygonTest_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) { // command + 2 required named args
        Tcl_WrongNumArgs(interp, 1, objv, "-contour contourMat -pt {x y} ?-measureDist bool?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-contour") || !args.count("-pt")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -contour or -pt", TCL_STATIC);
        return TCL_ERROR;
    }
    auto contourMat = get_mat(Tcl_GetString(args["-contour"]));
    if (!contourMat || contourMat->cols != 2) {
        Tcl_SetResult(interp, (char*)"-contour must be a Nx2 matrix", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point2f> contour;
    if (contourMat->type() == CV_32F) {
        for (int i = 0; i < contourMat->rows; ++i) {
            contour.emplace_back(contourMat->at<float>(i,0), contourMat->at<float>(i,1));
        }
    } else if (contourMat->type() == CV_64F) {
        for (int i = 0; i < contourMat->rows; ++i) {
            contour.emplace_back((float)contourMat->at<double>(i,0), (float)contourMat->at<double>(i,1));
        }
    } else {
        Tcl_SetResult(interp, (char*)"-contour must be CV_32F or CV_64F", TCL_STATIC);
        return TCL_ERROR;
    }
    int ptLen = 0;
    double *ptVals = nullptr;
    if (Tcl_ListObjGetElements(interp, args["-pt"], &ptLen, (Tcl_Obj***)&ptVals) != TCL_OK || ptLen != 2) {
        Tcl_SetResult(interp, (char*)"-pt must be a list of two numbers", TCL_STATIC);
        return TCL_ERROR;
    }
    double x, y;
    if (Tcl_GetDoubleFromObj(interp, ((Tcl_Obj**)ptVals)[0], &x) != TCL_OK || Tcl_GetDoubleFromObj(interp, ((Tcl_Obj**)ptVals)[1], &y) != TCL_OK) {
        Tcl_SetResult(interp, (char*)"-pt must be a list of two numbers", TCL_STATIC);
        return TCL_ERROR;
    }
    bool measureDist = false;
    if (args.count("-measureDist")) {
        int b = 0;
        if (Tcl_GetBooleanFromObj(interp, args["-measureDist"], &b) != TCL_OK) return TCL_ERROR;
        measureDist = b != 0;
    }
    double result = cv::pointPolygonTest(contour, cv::Point2f((float)x, (float)y), measureDist);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
// opencv::connectedComponentsWithStats image ?connectivity? ?ltype?
static int ConnectedComponentsWithStats_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 required named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-image imageMat ?-connectivity val? ?-ltype val?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -image", TCL_STATIC);
        return TCL_ERROR;
    }
    auto image = get_mat(Tcl_GetString(args["-image"]));
    int connectivity = 8;
    if (args.count("-connectivity")) {
        if (Tcl_GetIntFromObj(interp, args["-connectivity"], &connectivity) != TCL_OK) return TCL_ERROR;
    }
    int ltype = CV_32S;
    if (args.count("-ltype")) {
        if (Tcl_GetIntFromObj(interp, args["-ltype"], &ltype) != TCL_OK) return TCL_ERROR;
    }
    cv::Mat labels, stats, centroids;
    int nLabels = cv::connectedComponentsWithStats(*image, labels, stats, centroids, connectivity, ltype);
    auto labelsHandle = new_mat_handle(std::make_shared<cv::Mat>(labels));
    auto statsHandle = new_mat_handle(std::make_shared<cv::Mat>(stats));
    auto centroidsHandle = new_mat_handle(std::make_shared<cv::Mat>(centroids));
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, resultList, Tcl_NewStringObj(labelsHandle.c_str(), -1));
    Tcl_ListObjAppendElement(interp, resultList, Tcl_NewStringObj(statsHandle.c_str(), -1));
    Tcl_ListObjAppendElement(interp, resultList, Tcl_NewStringObj(centroidsHandle.c_str(), -1));
    Tcl_ListObjAppendElement(interp, resultList, Tcl_NewIntObj(nLabels));
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}
// opencv::findNonZero image
static int FindNonZero_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) { // command + 1 required named arg
        Tcl_WrongNumArgs(interp, 1, objv, "-image imageMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -image", TCL_STATIC);
        return TCL_ERROR;
    }
    auto image = get_mat(Tcl_GetString(args["-image"]));
    std::vector<cv::Point> points;
    cv::findNonZero(*image, points);
    auto result = std::make_shared<cv::Mat>((int)points.size(), 2, CV_32S);
    for (size_t i = 0; i < points.size(); ++i) {
        result->at<int>((int)i,0) = points[i].x;
        result->at<int>((int)i,1) = points[i].y;
    }
    auto handle = new_mat_handle(result);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// opencv::grabCut image mask rect bgdModel fgdModel iterCount mode
static int GrabCut_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 15) { // command + 7 required named args
        Tcl_WrongNumArgs(interp, 1, objv, "-image imageMat -mask maskMat -rect {x y w h} -bgdModel bgdModelMat -fgdModel fgdModelMat -iterCount n -mode mode");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    const char* required[] = {"-image","-mask","-rect","-bgdModel","-fgdModel","-iterCount","-mode"};
    for (auto r : required) {
        if (!args.count(r)) {
            Tcl_SetResult(interp, (char*)"Missing required argument", TCL_STATIC);
            return TCL_ERROR;
        }
    }
    auto image = get_mat(Tcl_GetString(args["-image"]));
    auto mask = get_mat(Tcl_GetString(args["-mask"]));
    auto bgdModel = get_mat(Tcl_GetString(args["-bgdModel"]));
    auto fgdModel = get_mat(Tcl_GetString(args["-fgdModel"]));
    int rectLen = 0;
    Tcl_Obj **rectElems = nullptr;
    if (Tcl_ListObjGetElements(interp, args["-rect"], &rectLen, &rectElems) != TCL_OK || rectLen != 4) {
        Tcl_SetResult(interp, (char*)"-rect must be a list of 4 integers", TCL_STATIC);
        return TCL_ERROR;
    }
    int rx, ry, rw, rh;
    if (Tcl_GetIntFromObj(interp, rectElems[0], &rx) != TCL_OK || Tcl_GetIntFromObj(interp, rectElems[1], &ry) != TCL_OK || Tcl_GetIntFromObj(interp, rectElems[2], &rw) != TCL_OK || Tcl_GetIntFromObj(interp, rectElems[3], &rh) != TCL_OK) {
        Tcl_SetResult(interp, (char*)"-rect must be a list of 4 integers", TCL_STATIC);
        return TCL_ERROR;
    }
    int iterCount = 0;
    if (Tcl_GetIntFromObj(interp, args["-iterCount"], &iterCount) != TCL_OK) return TCL_ERROR;
    int mode = 0;
    if (Tcl_GetIntFromObj(interp, args["-mode"], &mode) != TCL_OK) return TCL_ERROR;
    cv::Rect rect(rx, ry, rw, rh);
    cv::grabCut(*image, *mask, rect, *bgdModel, *fgdModel, iterCount, mode);
    // No return value, as mask, bgdModel, fgdModel are modified in-place
    return TCL_OK;
}
// opencv::floodFill image seedPoint newVal ?loDiff? ?upDiff? ?mask? ?flags?
static int FloodFill_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) { // command + 3 required named args
        Tcl_WrongNumArgs(interp, 1, objv, "-image imageMat -seedPoint {x y} -newVal {b g r} ?-loDiff {b g r}? ?-upDiff {b g r}? ?-mask maskMat? ?-flags val?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-seedPoint") || !args.count("-newVal")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -image, -seedPoint, or -newVal", TCL_STATIC);
        return TCL_ERROR;
    }
    auto image = get_mat(Tcl_GetString(args["-image"]));
    int seedLen = 0;
    Tcl_Obj **seedElems = nullptr;
    if (Tcl_ListObjGetElements(interp, args["-seedPoint"], &seedLen, &seedElems) != TCL_OK || seedLen != 2) {
        Tcl_SetResult(interp, (char*)"-seedPoint must be a list of 2 integers", TCL_STATIC);
        return TCL_ERROR;
    }
    int sx, sy;
    if (Tcl_GetIntFromObj(interp, seedElems[0], &sx) != TCL_OK || Tcl_GetIntFromObj(interp, seedElems[1], &sy) != TCL_OK) {
        Tcl_SetResult(interp, (char*)"-seedPoint must be a list of 2 integers", TCL_STATIC);
        return TCL_ERROR;
    }
    int newValLen = 0;
    Tcl_Obj **newValElems = nullptr;
    if (Tcl_ListObjGetElements(interp, args["-newVal"], &newValLen, &newValElems) != TCL_OK || (newValLen != 1 && newValLen != 3 && newValLen != 4)) {
        Tcl_SetResult(interp, (char*)"-newVal must be a list of 1, 3, or 4 integers", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Scalar newVal;
    for (int i = 0; i < newValLen; ++i) {
        int v;
        if (Tcl_GetIntFromObj(interp, newValElems[i], &v) != TCL_OK) {
            Tcl_SetResult(interp, (char*)"-newVal must be a list of integers", TCL_STATIC);
            return TCL_ERROR;
        }
        newVal[i] = v;
    }
    cv::Scalar loDiff = cv::Scalar();
    if (args.count("-loDiff")) {
        int loLen = 0;
        Tcl_Obj **loElems = nullptr;
        if (Tcl_ListObjGetElements(interp, args["-loDiff"], &loLen, &loElems) != TCL_OK || (loLen != 1 && loLen != 3 && loLen != 4)) {
            Tcl_SetResult(interp, (char*)"-loDiff must be a list of 1, 3, or 4 integers", TCL_STATIC);
            return TCL_ERROR;
        }
        for (int i = 0; i < loLen; ++i) {
            int v;
            if (Tcl_GetIntFromObj(interp, loElems[i], &v) != TCL_OK) {
                Tcl_SetResult(interp, (char*)"-loDiff must be a list of integers", TCL_STATIC);
                return TCL_ERROR;
            }
            loDiff[i] = v;
        }
    }
    cv::Scalar upDiff = cv::Scalar();
    if (args.count("-upDiff")) {
        int upLen = 0;
        Tcl_Obj **upElems = nullptr;
        if (Tcl_ListObjGetElements(interp, args["-upDiff"], &upLen, &upElems) != TCL_OK || (upLen != 1 && upLen != 3 && upLen != 4)) {
            Tcl_SetResult(interp, (char*)"-upDiff must be a list of 1, 3, or 4 integers", TCL_STATIC);
            return TCL_ERROR;
        }
        for (int i = 0; i < upLen; ++i) {
            int v;
            if (Tcl_GetIntFromObj(interp, upElems[i], &v) != TCL_OK) {
                Tcl_SetResult(interp, (char*)"-upDiff must be a list of integers", TCL_STATIC);
                return TCL_ERROR;
            }
            upDiff[i] = v;
        }
    }
    cv::Mat* mask = nullptr;
    if (args.count("-mask")) {
        mask = get_mat(Tcl_GetString(args["-mask"])).get();
    }
    int flags = 4; // default
    if (args.count("-flags")) {
        if (Tcl_GetIntFromObj(interp, args["-flags"], &flags) != TCL_OK) return TCL_ERROR;
    }
    int area = cv::floodFill(*image, mask ? *mask : cv::noArray(), cv::Point(sx, sy), newVal, nullptr, loDiff, upDiff, flags);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(area));
    return TCL_OK;
}
// opencv::convexityDefects contour hull
static int ConvexityDefects_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) { // command + 2 required named args
        Tcl_WrongNumArgs(interp, 1, objv, "-contour contourMat -hull hullMat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-contour") || !args.count("-hull")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -contour or -hull", TCL_STATIC);
        return TCL_ERROR;
    }
    auto contourMat = get_mat(Tcl_GetString(args["-contour"]));
    auto hullMat = get_mat(Tcl_GetString(args["-hull"]));
    if (!contourMat || contourMat->cols != 2) {
        Tcl_SetResult(interp, (char*)"-contour must be a Nx2 matrix", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!hullMat || hullMat->cols != 1) {
        Tcl_SetResult(interp, (char*)"-hull must be a Nx1 matrix of indices", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Point> contour;
    if (contourMat->type() == CV_32S) {
        for (int i = 0; i < contourMat->rows; ++i) {
            contour.emplace_back(contourMat->at<int>(i,0), contourMat->at<int>(i,1));
        }
    } else if (contourMat->type() == CV_32F) {
        for (int i = 0; i < contourMat->rows; ++i) {
            contour.emplace_back((int)contourMat->at<float>(i,0), (int)contourMat->at<float>(i,1));
        }
    } else if (contourMat->type() == CV_64F) {
        for (int i = 0; i < contourMat->rows; ++i) {
            contour.emplace_back((int)contourMat->at<double>(i,0), (int)contourMat->at<double>(i,1));
        }
    } else {
        Tcl_SetResult(interp, (char*)"-contour must be CV_32S, CV_32F, or CV_64F", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<int> hull;
    if (hullMat->type() == CV_32S) {
        for (int i = 0; i < hullMat->rows; ++i) {
            hull.push_back(hullMat->at<int>(i,0));
        }
    } else {
        Tcl_SetResult(interp, (char*)"-hull must be CV_32S", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Vec4i> defects;
    cv::convexityDefects(contour, hull, defects);
    auto result = std::make_shared<cv::Mat>((int)defects.size(), 4, CV_32S);
    for (size_t i = 0; i < defects.size(); ++i) {
        for (int j = 0; j < 4; ++j) {
            result->at<int>((int)i,j) = defects[i][j];
        }
    }
    auto handle = new_mat_handle(result);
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