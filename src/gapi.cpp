#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/gapi.hpp>
#include <opencv2/gapi/core.hpp>
#include <opencv2/gapi/imgproc.hpp>
#include <opencv2/gapi/cpu/gcpukernel.hpp>
#include <string>
#include <unordered_map>
#include <vector>

using namespace cv;
using namespace cv::gapi;

// Operation types for the op list
enum class GapiOpType {
    Blur,
    GaussianBlur,
    MedianBlur,
    CvtColor,
    Resize,
    Threshold,
    Canny,
    // Add more as needed
};

struct GapiOp {
    GapiOpType type;
    // Parameters for each op type
    int ksize = 0; // for blur/medianBlur
    int ksizeX = 0, ksizeY = 0; // for GaussianBlur
    double sigmaX = 0.0, sigmaY = 0.0;
    int code = 0; // for cvtColor
    int width = 0, height = 0; // for resize
    int interpolation = 1; // for resize (default INTER_LINEAR)
    double thresh = 0.0, maxval = 0.0; int threshType = 0; // for threshold
    double threshold1 = 0.0, threshold2 = 0.0; // for canny
    // Add more fields for other ops
};

// Handle management for G-API graphs and compiled pipelines
struct GapiGraph {
    std::vector<GapiOp> ops;
    // For execution
    GMat input;
    GMat output;
    GComputation comp;
    bool compiled = false;
};
static std::unordered_map<std::string, std::shared_ptr<GapiGraph>> gapi_graph_handles;
static int gapi_graph_counter = 0;

// opencv::gapi::createGraph
TCL_CMD_IMPL(OpencvGapiCreateGraph) {
    std::string handle = "gapi_graph_" + std::to_string(++gapi_graph_counter);
    auto graph = std::make_shared<GapiGraph>();
    gapi_graph_handles[handle] = graph;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::gapi::addBlur -graph <handle> -ksize <int>
TCL_CMD_IMPL(OpencvGapiAddBlur) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-ksize")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -ksize", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int ksize;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    if (ksize <= 0 || ksize % 2 == 0) {
        Tcl_SetResult(interp, (char*)"ksize must be positive and odd", TCL_STATIC);
        return TCL_ERROR;
    }
    GapiOp op;
    op.type = GapiOpType::Blur;
    op.ksize = ksize;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}

// opencv::gapi::addGaussianBlur -graph <handle> -ksizeX <int> -ksizeY <int> -sigmaX <float> ?-sigmaY <float>?
TCL_CMD_IMPL(OpencvGapiAddGaussianBlur) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-ksizeX") || !args.count("-ksizeY") || !args.count("-sigmaX")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -ksizeX -ksizeY -sigmaX", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int kx, ky; double sx, sy = 0.0;
    if (Tcl_GetIntFromObj(interp, args["-ksizeX"], &kx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksizeY"], &ky) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-sigmaX"], &sx) != TCL_OK) return TCL_ERROR;
    if (args.count("-sigmaY")) {
        if (Tcl_GetDoubleFromObj(interp, args["-sigmaY"], &sy) != TCL_OK) return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::GaussianBlur; op.ksizeX = kx; op.ksizeY = ky; op.sigmaX = sx; op.sigmaY = sy;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addMedianBlur -graph <handle> -ksize <int>
TCL_CMD_IMPL(OpencvGapiAddMedianBlur) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-ksize")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -ksize", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int ksize;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    if (ksize <= 0 || ksize % 2 == 0) {
        Tcl_SetResult(interp, (char*)"ksize must be positive and odd", TCL_STATIC);
        return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::MedianBlur; op.ksize = ksize;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addCvtColor -graph <handle> -code <int>
TCL_CMD_IMPL(OpencvGapiAddCvtColor) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-code")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -code", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int code;
    if (Tcl_GetIntFromObj(interp, args["-code"], &code) != TCL_OK) return TCL_ERROR;
    GapiOp op; op.type = GapiOpType::CvtColor; op.code = code;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addResize -graph <handle> -width <int> -height <int> ?-interpolation <int>?
TCL_CMD_IMPL(OpencvGapiAddResize) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-width") || !args.count("-height")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -width -height", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int width, height, interp = 1;
    if (Tcl_GetIntFromObj(interp, args["-width"], &width) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-height"], &height) != TCL_OK) return TCL_ERROR;
    if (args.count("-interpolation")) {
        if (Tcl_GetIntFromObj(interp, args["-interpolation"], &interp) != TCL_OK) return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::Resize; op.width = width; op.height = height; op.interpolation = interp;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addThreshold -graph <handle> -thresh <float> -maxval <float> -type <int>
TCL_CMD_IMPL(OpencvGapiAddThreshold) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-thresh") || !args.count("-maxval") || !args.count("-type")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -thresh -maxval -type", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double thresh, maxval; int ttype;
    if (Tcl_GetDoubleFromObj(interp, args["-thresh"], &thresh) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-maxval"], &maxval) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-type"], &ttype) != TCL_OK) return TCL_ERROR;
    GapiOp op; op.type = GapiOpType::Threshold; op.thresh = thresh; op.maxval = maxval; op.threshType = ttype;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addCanny -graph <handle> -threshold1 <float> -threshold2 <float>
TCL_CMD_IMPL(OpencvGapiAddCanny) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-threshold1") || !args.count("-threshold2")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -threshold1 -threshold2", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    double t1, t2;
    if (Tcl_GetDoubleFromObj(interp, args["-threshold1"], &t1) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, args["-threshold2"], &t2) != TCL_OK) return TCL_ERROR;
    GapiOp op; op.type = GapiOpType::Canny; op.threshold1 = t1; op.threshold2 = t2;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}

// Helper: build the computation graph from the op list
static void BuildGapiComputation(GapiGraph& graph) {
    graph.input = GMat();
    GMat cur = graph.input;
    for (const auto& op : graph.ops) {
        switch (op.type) {
            case GapiOpType::Blur:
                cur = cv::gapi::blur(cur, cv::Size(op.ksize, op.ksize));
                break;
            case GapiOpType::GaussianBlur:
                cur = cv::gapi::gaussianBlur(cur, cv::Size(op.ksizeX, op.ksizeY), op.sigmaX, op.sigmaY);
                break;
            case GapiOpType::MedianBlur:
                cur = cv::gapi::medianBlur(cur, op.ksize);
                break;
            case GapiOpType::CvtColor:
                cur = cv::gapi::cvtColor(cur, op.code);
                break;
            case GapiOpType::Resize:
                cur = cv::gapi::resize(cur, cv::Size(op.width, op.height), 0, 0, op.interpolation);
                break;
            case GapiOpType::Threshold:
                cur = cv::gapi::threshold(cur, op.thresh, op.maxval, op.threshType);
                break;
            case GapiOpType::Canny:
                cur = cv::gapi::Canny(cur, op.threshold1, op.threshold2);
                break;
            // Add more cases for other ops
        }
    }
    graph.output = cur;
    graph.comp = GComputation(graph.input, graph.output);
    graph.compiled = true;
}

// opencv::gapi::run -graph <handle> -input <mat>
TCL_CMD_IMPL(OpencvGapiRun) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat inMat = MatWrapper::GetMatFromObj(interp, args["-input"]);
    if (inMat.empty()) {
        Tcl_SetResult(interp, (char*)"Input matrix is empty", TCL_STATIC);
        return TCL_ERROR;
    }
    auto& graph = *it->second;
    if (graph.ops.empty()) {
        Tcl_SetResult(interp, (char*)"No operations defined in graph", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!graph.compiled) BuildGapiComputation(graph);
    cv::Mat outMat;
    graph.comp.apply(inMat, outMat, cv::compile_args(cv::gapi::core::cpu::kernels(), cv::gapi::imgproc::cpu::kernels()));
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(outMat));
    return TCL_OK;
}

// TCL: opencv::gapi::info
TCL_CMD_IMPL(OpencvGapiInfo) {
    Tcl_SetObjResult(interp, Tcl_NewStringObj("OpenCV G-API TCL binding loaded (multi-op graph)", -1));
    return TCL_OK;
}

// Registration function for gapi commands
extern "C" DLLEXPORT void RegisterGapiCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::gapi::info", OpencvGapiInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::createGraph", OpencvGapiCreateGraph_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addBlur", OpencvGapiAddBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addGaussianBlur", OpencvGapiAddGaussianBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addMedianBlur", OpencvGapiAddMedianBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addCvtColor", OpencvGapiAddCvtColor_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addResize", OpencvGapiAddResize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addThreshold", OpencvGapiAddThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addCanny", OpencvGapiAddCanny_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::run", OpencvGapiRun_Cmd, nullptr, nullptr);
} 