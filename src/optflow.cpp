#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/optflow.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::optflow;

// Handle management for optical flow algorithms
static std::unordered_map<std::string, Ptr<DualTVL1OpticalFlow>> dualtvl1_handles;
static int dualtvl1_counter = 0;
static std::unordered_map<std::string, Ptr<DenseOpticalFlow>> deepflow_handles;
static int deepflow_counter = 0;
static std::unordered_map<std::string, Ptr<DenseOpticalFlow>> pcaflow_handles;
static int pcaflow_counter = 0;
static std::unordered_map<std::string, Ptr<DenseOpticalFlow>> denserlof_handles;
static int denserlof_counter = 0;
static std::unordered_map<std::string, Ptr<DenseOpticalFlow>> simpleflow_handles;
static int simpleflow_counter = 0;
static std::unordered_map<std::string, Ptr<SparseOpticalFlow>> sparserlof_handles;
static int sparserlof_counter = 0;
static std::unordered_map<std::string, Ptr<DenseOpticalFlow>> sparsetodense_handles;
static int sparsetodense_counter = 0;

// Skeleton stub command for optflow
TCL_CMD_IMPL(OpencvOptflowInfo) {
    Tcl_SetResult(interp, (char*)"optflow module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// TCL: opencv::optflow::createDualTVL1
TCL_CMD_IMPL(OpencvOptflowCreateDualTVL1) {
    std::string handle = "dualtvl1_" + std::to_string(++dualtvl1_counter);
    dualtvl1_handles[handle] = createOptFlow_DualTVL1();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::optflow::createDeepFlow
TCL_CMD_IMPL(OpencvOptflowCreateDeepFlow) {
    std::string handle = "deepflow_" + std::to_string(++deepflow_counter);
    deepflow_handles[handle] = createOptFlow_DeepFlow();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::optflow::createPCAFlow
TCL_CMD_IMPL(OpencvOptflowCreatePCAFlow) {
    std::string handle = "pcaflow_" + std::to_string(++pcaflow_counter);
    pcaflow_handles[handle] = createOptFlow_PCAFlow();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::optflow::createDenseRLOF
TCL_CMD_IMPL(OpencvOptflowCreateDenseRLOF) {
    std::string handle = "denserlof_" + std::to_string(++denserlof_counter);
    denserlof_handles[handle] = createOptFlow_DenseRLOF();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::optflow::createSimpleFlow
TCL_CMD_IMPL(OpencvOptflowCreateSimpleFlow) {
    std::string handle = "simpleflow_" + std::to_string(++simpleflow_counter);
    simpleflow_handles[handle] = createOptFlow_SimpleFlow();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::optflow::createSparseRLOF
TCL_CMD_IMPL(OpencvOptflowCreateSparseRLOF) {
    std::string handle = "sparserlof_" + std::to_string(++sparserlof_counter);
    sparserlof_handles[handle] = createOptFlow_SparseRLOF();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::optflow::createSparseToDense
TCL_CMD_IMPL(OpencvOptflowCreateSparseToDense) {
    std::string handle = "sparsetodense_" + std::to_string(++sparsetodense_counter);
    sparsetodense_handles[handle] = createOptFlow_SparseToDense();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::optflow::calcOpticalFlowSF -from val -to val -layers int -averagingBlockSize int -maxFlow int
TCL_CMD_IMPL(OpencvOptflowCalcOpticalFlowSF) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-from") || !args.count("-to") || !args.count("-layers") || !args.count("-averagingBlockSize") || !args.count("-maxFlow")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -from -to -layers -averagingBlockSize -maxFlow", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat from = MatWrapper::GetMatFromObj(interp, args["-from"]);
    cv::Mat to = MatWrapper::GetMatFromObj(interp, args["-to"]);
    int layers, averagingBlockSize, maxFlow;
    Tcl_GetIntFromObj(interp, args["-layers"], &layers);
    Tcl_GetIntFromObj(interp, args["-averagingBlockSize"], &averagingBlockSize);
    Tcl_GetIntFromObj(interp, args["-maxFlow"], &maxFlow);
    cv::Mat flow;
    calcOpticalFlowSF(from, to, flow, layers, averagingBlockSize, maxFlow);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(flow));
    return TCL_OK;
}
// TCL: opencv::optflow::calcOpticalFlowDenseRLOF -from val -to val
TCL_CMD_IMPL(OpencvOptflowCalcOpticalFlowDenseRLOF) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-from") || !args.count("-to")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -from -to", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat from = MatWrapper::GetMatFromObj(interp, args["-from"]);
    cv::Mat to = MatWrapper::GetMatFromObj(interp, args["-to"]);
    cv::Mat flow;
    calcOpticalFlowDenseRLOF(from, to, flow);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(flow));
    return TCL_OK;
}
// TCL: opencv::optflow::calcOpticalFlowSparseRLOF -prevImg val -nextImg val -prevPts val
TCL_CMD_IMPL(OpencvOptflowCalcOpticalFlowSparseRLOF) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-prevImg") || !args.count("-nextImg") || !args.count("-prevPts")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -prevImg -nextImg -prevPts", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat prevImg = MatWrapper::GetMatFromObj(interp, args["-prevImg"]);
    cv::Mat nextImg = MatWrapper::GetMatFromObj(interp, args["-nextImg"]);
    // Assume GetPoint2fVecFromObj is available as in tracking.cpp
    std::vector<cv::Point2f> prevPts = GetPoint2fVecFromObj(interp, args["-prevPts"]);
    std::vector<cv::Point2f> nextPts;
    std::vector<uchar> status;
    std::vector<float> err;
    calcOpticalFlowSparseRLOF(prevImg, nextImg, prevPts, nextPts, status, err);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : nextPts) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
        Tcl_ListObjAppendElement(interp, result, ptList);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::optflow::calcOpticalFlowSparseToDense -from val -to val
TCL_CMD_IMPL(OpencvOptflowCalcOpticalFlowSparseToDense) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-from") || !args.count("-to")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -from -to", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat from = MatWrapper::GetMatFromObj(interp, args["-from"]);
    cv::Mat to = MatWrapper::GetMatFromObj(interp, args["-to"]);
    cv::Mat flow;
    calcOpticalFlowSparseToDense(from, to, flow);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(flow));
    return TCL_OK;
}

// TCL: opencv::optflow::readOpticalFlow -filename val
TCL_CMD_IMPL(OpencvOptflowReadOpticalFlow) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    cv::Mat flow = readOpticalFlow(filename);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(flow));
    return TCL_OK;
}
// TCL: opencv::optflow::writeOpticalFlow -filename val -flow val
TCL_CMD_IMPL(OpencvOptflowWriteOpticalFlow) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-filename") || !args.count("-flow")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -filename -flow", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    cv::Mat flow = MatWrapper::GetMatFromObj(interp, args["-flow"]);
    bool ok = writeOpticalFlow(filename, flow);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}

// Registration function for optflow commands
extern "C" DLLEXPORT void RegisterOptflowCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::optflow::info", OpencvOptflowInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::createDualTVL1", OpencvOptflowCreateDualTVL1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::createDeepFlow", OpencvOptflowCreateDeepFlow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::createPCAFlow", OpencvOptflowCreatePCAFlow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::createDenseRLOF", OpencvOptflowCreateDenseRLOF_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::createSimpleFlow", OpencvOptflowCreateSimpleFlow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::createSparseRLOF", OpencvOptflowCreateSparseRLOF_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::createSparseToDense", OpencvOptflowCreateSparseToDense_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::calcOpticalFlowSF", OpencvOptflowCalcOpticalFlowSF_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::calcOpticalFlowDenseRLOF", OpencvOptflowCalcOpticalFlowDenseRLOF_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::calcOpticalFlowSparseRLOF", OpencvOptflowCalcOpticalFlowSparseRLOF_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::calcOpticalFlowSparseToDense", OpencvOptflowCalcOpticalFlowSparseToDense_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::readOpticalFlow", OpencvOptflowReadOpticalFlow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::writeOpticalFlow", OpencvOptflowWriteOpticalFlow_Cmd, nullptr, nullptr);
} 