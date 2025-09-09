#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/gapi.hpp>
#include <opencv2/gapi/core.hpp>
#include <opencv2/gapi/imgproc.hpp>
#include <opencv2/gapi/cpu/core.hpp>
#include <opencv2/gapi/cpu/imgproc.hpp>
#include <opencv2/gapi/ocl/core.hpp>
#include <opencv2/gapi/ocl/imgproc.hpp>
#include <string>
#include <unordered_map>
#include <vector>

using namespace cv;
using namespace cv::gapi;

// Helper: parse named arguments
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

// Operation types for the op list
enum class GapiOpType {
    Blur,
    GaussianBlur,
    MedianBlur,
    CvtColor,
    Resize,
    Threshold,
    Canny,
    Erode,
    Dilate,
    MorphologyEx,
    Sobel,
    Laplacian,
    Scharr,
    EqualizeHist,
    Add,
    Subtract,
    Multiply,
    Divide,
    AbsDiff,
    BitwiseAnd,
    BitwiseOr,
    BitwiseXor,
    BitwiseNot,
    // Add more as needed
};

struct GapiOp {
    GapiOpType type;
    // Parameters for each op type
    int ksize = 0; // for blur/medianBlur
    int ksizeX = 0, ksizeY = 0; // for GaussianBlur, Sobel, Scharr
    double sigmaX = 0.0, sigmaY = 0.0;
    int code = 0; // for cvtColor
    int width = 0, height = 0; // for resize
    int interpolation = 1; // for resize (default INTER_LINEAR)
    double thresh = 0.0, maxval = 0.0; int threshType = 0; // for threshold
    double threshold1 = 0.0, threshold2 = 0.0; // for canny
    int morphType = 0, morphKsize = 0, morphIterations = 1; // for morphologyEx
    int sobelDx = 0, sobelDy = 0, sobelDdepth = -1; double sobelScale = 1.0, sobelDelta = 0.0;
    int laplacianDdepth = -1; double laplacianScale = 1.0, laplacianDelta = 0.0;
    int scharrDx = 0, scharrDy = 0, scharrDdepth = -1;
    // For binary ops (add, subtract, multiply, divide, absdiff, bitwise ops)
    bool isBinary = false;
    // New: input/output indices for graph topology
    int inputIndex = -1; // -1 means "last output"
    int outputIndex = -1; // -1 means "first output" (for future use)
};

// Handle management for G-API graphs and compiled pipelines
struct GapiGraph {
    std::vector<GapiOp> ops;
    // For execution
    std::vector<std::string> inputNames;
    std::vector<std::string> outputNames;
    std::vector<GMat> inputs;
    std::vector<GMat> outputs;
    std::unique_ptr<GComputation> comp;
    bool compiled = false;
    std::string backend = "cpu"; // default backend
    
    GapiGraph() : comp(nullptr) {}
};
static std::unordered_map<std::string, std::shared_ptr<GapiGraph>> gapi_graph_handles;
static int gapi_graph_counter = 0;

// Macro to add inputIndex/outputIndex parsing to op-adding commands
#define GAPI_PARSE_IO_INDEX \
    int inputIndex = -1, outputIndex = -1; \
    if (args.count("-inputIndex")) { Tcl_GetIntFromObj(interp, args["-inputIndex"], &inputIndex); } \
    if (args.count("-outputIndex")) { Tcl_GetIntFromObj(interp, args["-outputIndex"], &outputIndex); }

// opencv::gapi::createGraph -inputs {in1 in2 ...} -outputs {out1 out2 ...}
TCL_CMD_IMPL(OpencvGapiCreateGraph) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    std::vector<std::string> inputNames, outputNames;
    if (args.count("-inputs")) {
        Tcl_Obj** elems; int len;
        if (Tcl_ListObjGetElements(interp, args["-inputs"], &len, &elems) != TCL_OK) return TCL_ERROR;
        for (int i = 0; i < len; ++i) inputNames.push_back(Tcl_GetString(elems[i]));
    } else {
        inputNames.push_back("input"); // default single input
    }
    if (args.count("-outputs")) {
        Tcl_Obj** elems; int len;
        if (Tcl_ListObjGetElements(interp, args["-outputs"], &len, &elems) != TCL_OK) return TCL_ERROR;
        for (int i = 0; i < len; ++i) outputNames.push_back(Tcl_GetString(elems[i]));
    } else {
        outputNames.push_back("output"); // default single output
    }
    std::string handle = "gapi_graph_" + std::to_string(++gapi_graph_counter);
    auto graph = std::make_shared<GapiGraph>();
    graph->inputNames = inputNames;
    graph->outputNames = outputNames;
    graph->inputs.resize(inputNames.size());
    graph->outputs.resize(outputNames.size());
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
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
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
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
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
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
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
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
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
    int width, height, interpolation = 1;
    if (Tcl_GetIntFromObj(interp, args["-width"], &width) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-height"], &height) != TCL_OK) return TCL_ERROR;
    if (args.count("-interpolation")) {
        if (Tcl_GetIntFromObj(interp, args["-interpolation"], &interpolation) != TCL_OK) return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::Resize; op.width = width; op.height = height; op.interpolation = interpolation;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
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
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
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
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}

// opencv::gapi::addErode -graph <handle> -ksize <int> ?-iterations <int>?
TCL_CMD_IMPL(OpencvGapiAddErode) {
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
    int ksize, iterations = 1;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    if (args.count("-iterations")) {
        if (Tcl_GetIntFromObj(interp, args["-iterations"], &iterations) != TCL_OK) return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::Erode; op.ksize = ksize; op.morphIterations = iterations;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addDilate -graph <handle> -ksize <int> ?-iterations <int>?
TCL_CMD_IMPL(OpencvGapiAddDilate) {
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
    int ksize, iterations = 1;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    if (args.count("-iterations")) {
        if (Tcl_GetIntFromObj(interp, args["-iterations"], &iterations) != TCL_OK) return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::Dilate; op.ksize = ksize; op.morphIterations = iterations;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addMorphologyEx -graph <handle> -op <int> -ksize <int> ?-iterations <int>?
TCL_CMD_IMPL(OpencvGapiAddMorphologyEx) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-op") || !args.count("-ksize")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -op -ksize", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int opType, ksize, iterations = 1;
    if (Tcl_GetIntFromObj(interp, args["-op"], &opType) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    if (args.count("-iterations")) {
        if (Tcl_GetIntFromObj(interp, args["-iterations"], &iterations) != TCL_OK) return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::MorphologyEx; op.morphType = opType; op.morphKsize = ksize; op.morphIterations = iterations;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addSobel -graph <handle> -dx <int> -dy <int> -ksize <int> ?-ddepth <int>? ?-scale <float>? ?-delta <float>?
TCL_CMD_IMPL(OpencvGapiAddSobel) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-dx") || !args.count("-dy") || !args.count("-ksize")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -dx -dy -ksize", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int dx, dy, ksize, ddepth = -1; double scale = 1.0, delta = 0.0;
    if (Tcl_GetIntFromObj(interp, args["-dx"], &dx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-dy"], &dy) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    if (args.count("-ddepth")) Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth);
    if (args.count("-scale")) Tcl_GetDoubleFromObj(interp, args["-scale"], &scale);
    if (args.count("-delta")) Tcl_GetDoubleFromObj(interp, args["-delta"], &delta);
    GapiOp op; op.type = GapiOpType::Sobel; op.sobelDx = dx; op.sobelDy = dy; op.ksize = ksize; op.sobelDdepth = ddepth; op.sobelScale = scale; op.sobelDelta = delta;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addLaplacian -graph <handle> -ksize <int> ?-ddepth <int>? ?-scale <float>? ?-delta <float>?
TCL_CMD_IMPL(OpencvGapiAddLaplacian) {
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
    int ksize, ddepth = -1; double scale = 1.0, delta = 0.0;
    if (Tcl_GetIntFromObj(interp, args["-ksize"], &ksize) != TCL_OK) return TCL_ERROR;
    if (args.count("-ddepth")) Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth);
    if (args.count("-scale")) Tcl_GetDoubleFromObj(interp, args["-scale"], &scale);
    if (args.count("-delta")) Tcl_GetDoubleFromObj(interp, args["-delta"], &delta);
    GapiOp op; op.type = GapiOpType::Laplacian; op.ksize = ksize; op.laplacianDdepth = ddepth; op.laplacianScale = scale; op.laplacianDelta = delta;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addScharr -graph <handle> -dx <int> -dy <int> ?-ddepth <int>?
TCL_CMD_IMPL(OpencvGapiAddScharr) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-dx") || !args.count("-dy")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -dx -dy", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int dx, dy, ddepth = -1;
    if (Tcl_GetIntFromObj(interp, args["-dx"], &dx) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-dy"], &dy) != TCL_OK) return TCL_ERROR;
    if (args.count("-ddepth")) Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth);
    GapiOp op; op.type = GapiOpType::Scharr; op.scharrDx = dx; op.scharrDy = dy; op.scharrDdepth = ddepth;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// opencv::gapi::addEqualizeHist -graph <handle>
TCL_CMD_IMPL(OpencvGapiAddEqualizeHist) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -graph", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    GapiOp op; op.type = GapiOpType::EqualizeHist;
    GAPI_PARSE_IO_INDEX
    op.inputIndex = inputIndex;
    op.outputIndex = outputIndex;
    it->second->ops.push_back(op);
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}
// For binary and unary core ops, we will treat them as unary for now (single input)
#define GAPI_CORE_UNARY_OP_IMPL(NAME, TYPE) \
TCL_CMD_IMPL(OpencvGapiAdd##NAME) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-graph")) { \
        Tcl_SetResult(interp, (char*)"Missing required argument: -graph", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-graph"]); \
    auto it = gapi_graph_handles.find(handle); \
    if (it == gapi_graph_handles.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    GapiOp op; op.type = GapiOpType::TYPE; \
    GAPI_PARSE_IO_INDEX \
    op.inputIndex = inputIndex; \
    op.outputIndex = outputIndex; \
    it->second->ops.push_back(op); \
    it->second->compiled = false; \
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC); \
    return TCL_OK; \
}
GAPI_CORE_UNARY_OP_IMPL(Add, Add)
GAPI_CORE_UNARY_OP_IMPL(Subtract, Subtract)
GAPI_CORE_UNARY_OP_IMPL(Multiply, Multiply)
GAPI_CORE_UNARY_OP_IMPL(Divide, Divide)
GAPI_CORE_UNARY_OP_IMPL(AbsDiff, AbsDiff)
GAPI_CORE_UNARY_OP_IMPL(BitwiseAnd, BitwiseAnd)
GAPI_CORE_UNARY_OP_IMPL(BitwiseOr, BitwiseOr)
GAPI_CORE_UNARY_OP_IMPL(BitwiseXor, BitwiseXor)
GAPI_CORE_UNARY_OP_IMPL(BitwiseNot, BitwiseNot)
#undef GAPI_CORE_UNARY_OP_IMPL

// Helper: build the computation graph from the op list
static void BuildGapiComputation(GapiGraph& graph) {
    graph.inputs.clear();
    graph.outputs.clear();
    for (const auto& name : graph.inputNames) {
        graph.inputs.push_back(GMat()); // Placeholder for now
    }
    for (const auto& name : graph.outputNames) {
        graph.outputs.push_back(GMat()); // Placeholder for now
    }
    std::vector<GMat> intermediates = graph.inputs;
    for (const auto& op : graph.ops) {
        int idx = (op.inputIndex >= 0 && op.inputIndex < (int)intermediates.size()) ? op.inputIndex : (int)intermediates.size() - 1;
        GMat cur = intermediates[idx];
        GMat result;
        switch (op.type) {
            case GapiOpType::Blur:
                result = cv::gapi::blur(cur, cv::Size(op.ksize, op.ksize));
                break;
            case GapiOpType::GaussianBlur:
                result = cv::gapi::gaussianBlur(cur, cv::Size(op.ksizeX, op.ksizeY), op.sigmaX, op.sigmaY);
                break;
            case GapiOpType::MedianBlur:
                result = cv::gapi::medianBlur(cur, op.ksize);
                break;
            case GapiOpType::CvtColor:
                // cvtColor is not available in GAPI, skip for now
                result = cur;
                break;
            case GapiOpType::Resize:
                result = cv::gapi::resize(cur, cv::Size(op.width, op.height), 0, 0, op.interpolation);
                break;
            case GapiOpType::Threshold:
                // threshold is not available in GAPI, skip for now
                result = cur;
                break;
            case GapiOpType::Canny:
                result = cv::gapi::Canny(cur, op.threshold1, op.threshold2);
                break;
            case GapiOpType::Erode:
                result = cv::gapi::erode(cur, cv::getStructuringElement(cv::MORPH_RECT, cv::Size(op.ksize, op.ksize)), cv::Point(-1,-1), op.morphIterations);
                break;
            case GapiOpType::Dilate:
                result = cv::gapi::dilate(cur, cv::getStructuringElement(cv::MORPH_RECT, cv::Size(op.ksize, op.ksize)), cv::Point(-1,-1), op.morphIterations);
                break;
            case GapiOpType::MorphologyEx:
                result = cv::gapi::morphologyEx(cur, static_cast<cv::MorphTypes>(op.morphType), cv::getStructuringElement(cv::MORPH_RECT, cv::Size(op.morphKsize, op.morphKsize)), cv::Point(-1,-1), op.morphIterations);
                break;
            case GapiOpType::Sobel:
                result = cv::gapi::Sobel(cur, op.sobelDdepth, op.sobelDx, op.sobelDy, op.ksize, op.sobelScale, op.sobelDelta);
                break;
            case GapiOpType::Laplacian:
                result = cv::gapi::Laplacian(cur, op.laplacianDdepth, op.ksize, op.laplacianScale, op.laplacianDelta);
                break;
            case GapiOpType::Scharr:
                // Scharr is not available in GAPI, use Sobel with ksize=-1 instead
                result = cv::gapi::Sobel(cur, op.scharrDdepth, op.scharrDx, op.scharrDy, -1, 1.0, 0.0);
                break;
            case GapiOpType::EqualizeHist:
                result = cv::gapi::equalizeHist(cur);
                break;
            case GapiOpType::Add:
                result = cv::gapi::add(cur, cur);
                break;
            case GapiOpType::Subtract:
                result = cv::gapi::sub(cur, cur);
                break;
            case GapiOpType::Multiply:
                result = cv::gapi::mul(cur, cur);
                break;
            case GapiOpType::Divide:
                result = cv::gapi::div(cur, cur, 1.0);
                break;
            case GapiOpType::AbsDiff:
                result = cv::gapi::absDiff(cur, cur);
                break;
            case GapiOpType::BitwiseAnd:
                result = cv::gapi::bitwise_and(cur, cur);
                break;
            case GapiOpType::BitwiseOr:
                result = cv::gapi::bitwise_or(cur, cur);
                break;
            case GapiOpType::BitwiseXor:
                result = cv::gapi::bitwise_xor(cur, cur);
                break;
            case GapiOpType::BitwiseNot:
                result = cv::gapi::bitwise_not(cur);
                break;
            // Add more cases for other ops
        }
        intermediates.push_back(result);
    }
    // Assign the last N intermediates to outputs
    for (size_t i = 0; i < graph.outputs.size(); ++i) {
        graph.outputs[i] = intermediates[intermediates.size() - graph.outputs.size() + i];
    }
    graph.comp = std::make_unique<GComputation>(graph.inputs, graph.outputs);
    graph.compiled = true;
}

// opencv::gapi::setBackend -graph <handle> -backend <string>
TCL_CMD_IMPL(OpencvGapiSetBackend) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-backend")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -backend", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    std::string backend = Tcl_GetString(args["-backend"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    if (backend != "cpu" && backend != "ocl") {
        Tcl_SetResult(interp, (char*)"Unsupported backend (supported: cpu, ocl)", TCL_STATIC);
        return TCL_ERROR;
    }
    it->second->backend = backend;
    it->second->compiled = false;
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
    return TCL_OK;
}

// opencv::gapi::run -graph <handle> -inputs {mat1 mat2 ...}
TCL_CMD_IMPL(OpencvGapiRun) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph") || !args.count("-inputs")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -graph -inputs", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_Obj** elems; int len;
    if (Tcl_ListObjGetElements(interp, args["-inputs"], &len, &elems) != TCL_OK) return TCL_ERROR;
    auto& graph = *it->second;
    if (graph.ops.empty()) {
        Tcl_SetResult(interp, (char*)"No operations defined in graph", TCL_STATIC);
        return TCL_ERROR;
    }
    if (len != (int)graph.inputNames.size()) {
        Tcl_SetResult(interp, (char*)"Number of input matrices does not match graph inputs", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> inMats;
    for (int i = 0; i < len; ++i) {
        cv::Mat m = MatWrapper::GetMatFromObj(interp, elems[i]);
        if (m.empty()) {
            Tcl_SetResult(interp, (char*)"One or more input matrices are empty", TCL_STATIC);
            return TCL_ERROR;
        }
        inMats.push_back(m);
    }
    if (!graph.compiled) BuildGapiComputation(graph);
    std::vector<cv::Mat> outMats(graph.outputNames.size());
    if (graph.backend == "cpu") {
        graph.comp->apply(inMats, outMats, cv::compile_args(cv::gapi::core::cpu::kernels(), cv::gapi::imgproc::cpu::kernels()));
    } else if (graph.backend == "ocl") {
        graph.comp->apply(inMats, outMats, cv::compile_args(cv::gapi::core::ocl::kernels(), cv::gapi::imgproc::ocl::kernels()));
    } else {
        Tcl_SetResult(interp, (char*)"Unknown backend", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_Obj* resultList = Tcl_NewListObj(0, nullptr);
    for (const auto& m : outMats) {
        Tcl_ListObjAppendElement(interp, resultList, MatWrapper::NewObjFromMat(m));
    }
    Tcl_SetObjResult(interp, resultList);
    return TCL_OK;
}

// opencv::gapi::destroyGraph -graph <handle>
TCL_CMD_IMPL(OpencvGapiDestroyGraph) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-graph")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -graph", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-graph"]);
    auto it = gapi_graph_handles.find(handle);
    if (it == gapi_graph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid G-API graph handle", TCL_STATIC);
        return TCL_ERROR;
    }
    gapi_graph_handles.erase(it);
    Tcl_SetResult(interp, (char*)"OK", TCL_STATIC);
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
    Tcl_CreateObjCommand(interp, "opencv::gapi::addErode", OpencvGapiAddErode_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addDilate", OpencvGapiAddDilate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addMorphologyEx", OpencvGapiAddMorphologyEx_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addSobel", OpencvGapiAddSobel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addLaplacian", OpencvGapiAddLaplacian_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addScharr", OpencvGapiAddScharr_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addEqualizeHist", OpencvGapiAddEqualizeHist_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addAdd", OpencvGapiAddAdd_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addSubtract", OpencvGapiAddSubtract_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addMultiply", OpencvGapiAddMultiply_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addDivide", OpencvGapiAddDivide_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addAbsDiff", OpencvGapiAddAbsDiff_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addBitwiseAnd", OpencvGapiAddBitwiseAnd_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addBitwiseOr", OpencvGapiAddBitwiseOr_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addBitwiseXor", OpencvGapiAddBitwiseXor_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::addBitwiseNot", OpencvGapiAddBitwiseNot_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::setBackend", OpencvGapiSetBackend_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::run", OpencvGapiRun_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::gapi::destroyGraph", OpencvGapiDestroyGraph_Cmd, nullptr, nullptr);
} 