#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/gapi.hpp>
#include <opencv2/gapi/core.hpp>
#include <opencv2/gapi/imgproc.hpp>
#include <opencv2/gapi/cpu/gcpukernel.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::gapi;

// Handle management for G-API graphs and compiled pipelines
struct GapiGraph {
    GMat input;
    GMat output;
    GComputation comp;
    bool has_blur = false;
    int ksize = 0;
};
static std::unordered_map<std::string, std::shared_ptr<GapiGraph>> gapi_graph_handles;
static int gapi_graph_counter = 0;

// opencv::gapi::createGraph
TCL_CMD_IMPL(OpencvGapiCreateGraph) {
    std::string handle = "gapi_graph_" + std::to_string(++gapi_graph_counter);
    auto graph = std::make_shared<GapiGraph>();
    graph->input = GMat();
    graph->output = graph->input; // initially, output = input
    graph->comp = GComputation(graph->input, graph->output);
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
    auto& graph = it->second;
    // Only allow one blur op for this skeleton
    graph->output = cv::gapi::blur(graph->input, cv::Size(ksize, ksize));
    graph->comp = GComputation(graph->input, graph->output);
    graph->has_blur = true;
    graph->ksize = ksize;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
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
    auto& graph = it->second;
    if (!graph->has_blur) {
        Tcl_SetResult(interp, (char*)"No operation defined in graph (addBlur first)", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat outMat;
    graph->comp.apply(inMat, outMat, cv::compile_args(cv::gapi::core::cpu::kernels(), cv::gapi::imgproc::cpu::kernels()));
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(outMat));
    return TCL_OK;
}

// TCL: opencv::gapi::info
TCL_CMD_IMPL(OpencvGapiInfo) {
    Tcl_SetObjResult(interp, Tcl_NewStringObj("OpenCV G-API TCL binding loaded (skeleton)", -1));
    return TCL_OK;
}

// Registration function for gapi commands
extern "C" DLLEXPORT void RegisterGapiCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::gapi::info", OpencvGapiInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::createGraph", OpencvGapiCreateGraph_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addBlur", OpencvGapiAddBlur_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::run", OpencvGapiRun_Cmd, nullptr, nullptr);
} 