#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/optflow.hpp>
#include <opencv2/optflow/motempl.hpp>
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

// Helper: Convert Tcl list to vector<Point2f>
static std::vector<cv::Point2f> GetPoint2fVecFromObj(Tcl_Interp* interp, Tcl_Obj* listObj) {
    std::vector<cv::Point2f> pts;
    int len;
    Tcl_ListObjLength(interp, listObj, &len);
    for (int i = 0; i < len; ++i) {
        Tcl_Obj* ptObj;
        Tcl_ListObjIndex(interp, listObj, i, &ptObj);
        int ptLen;
        Tcl_ListObjLength(interp, ptObj, &ptLen);
        if (ptLen != 2) continue;
        Tcl_Obj* xObj; Tcl_Obj* yObj;
        Tcl_ListObjIndex(interp, ptObj, 0, &xObj);
        Tcl_ListObjIndex(interp, ptObj, 1, &yObj);
        double x, y;
        Tcl_GetDoubleFromObj(interp, xObj, &x);
        Tcl_GetDoubleFromObj(interp, yObj, &y);
        pts.emplace_back(x, y);
    }
    return pts;
}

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

// TCL: opencv::optflow::updateMotionHistory -silhouette val -mhi val -timestamp double -duration double
TCL_CMD_IMPL(OpencvOptflowUpdateMotionHistory) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-silhouette") || !args.count("-mhi") || !args.count("-timestamp") || !args.count("-duration")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -silhouette -mhi -timestamp -duration", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat silhouette = MatWrapper::GetMatFromObj(interp, args["-silhouette"]);
    cv::Mat mhi = MatWrapper::GetMatFromObj(interp, args["-mhi"]);
    double timestamp, duration;
    Tcl_GetDoubleFromObj(interp, args["-timestamp"], &timestamp);
    Tcl_GetDoubleFromObj(interp, args["-duration"], &duration);
    cv::motempl::updateMotionHistory(silhouette, mhi, timestamp, duration);
    Tcl_SetObjResult(interp, MatWrapper::NewObjFromMat(mhi));
    return TCL_OK;
}
// TCL: opencv::optflow::calcMotionGradient -mhi val -delta1 double -delta2 double
TCL_CMD_IMPL(OpencvOptflowCalcMotionGradient) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-mhi") || !args.count("-delta1") || !args.count("-delta2")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -mhi -delta1 -delta2", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat mhi = MatWrapper::GetMatFromObj(interp, args["-mhi"]);
    double delta1, delta2;
    Tcl_GetDoubleFromObj(interp, args["-delta1"], &delta1);
    Tcl_GetDoubleFromObj(interp, args["-delta2"], &delta2);
    cv::Mat mask, orientation;
    cv::motempl::calcMotionGradient(mhi, mask, orientation, delta1, delta2);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::NewObjFromMat(mask));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::NewObjFromMat(orientation));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::optflow::calcGlobalOrientation -orientation val -mask val -mhi val -timestamp double -duration double
TCL_CMD_IMPL(OpencvOptflowCalcGlobalOrientation) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-orientation") || !args.count("-mask") || !args.count("-mhi") || !args.count("-timestamp") || !args.count("-duration")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -orientation -mask -mhi -timestamp -duration", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat orientation = MatWrapper::GetMatFromObj(interp, args["-orientation"]);
    cv::Mat mask = MatWrapper::GetMatFromObj(interp, args["-mask"]);
    cv::Mat mhi = MatWrapper::GetMatFromObj(interp, args["-mhi"]);
    double timestamp, duration;
    Tcl_GetDoubleFromObj(interp, args["-timestamp"], &timestamp);
    Tcl_GetDoubleFromObj(interp, args["-duration"], &duration);
    double angle = cv::motempl::calcGlobalOrientation(orientation, mask, mhi, timestamp, duration);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(angle));
    return TCL_OK;
}
// TCL: opencv::optflow::segmentMotion -mhi val -timestamp double -segThresh double
TCL_CMD_IMPL(OpencvOptflowSegmentMotion) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-mhi") || !args.count("-timestamp") || !args.count("-segThresh")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -mhi -timestamp -segThresh", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat mhi = MatWrapper::GetMatFromObj(interp, args["-mhi"]);
    double timestamp, segThresh;
    Tcl_GetDoubleFromObj(interp, args["-timestamp"], &timestamp);
    Tcl_GetDoubleFromObj(interp, args["-segThresh"], &segThresh);
    cv::Mat segmask;
    std::vector<cv::Rect> boundingRects;
    cv::motempl::segmentMotion(mhi, segmask, boundingRects, timestamp, segThresh);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::NewObjFromMat(segmask));
    Tcl_Obj* rectsList = Tcl_NewListObj(0, nullptr);
    for (const auto& rect : boundingRects) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(rect.height));
        Tcl_ListObjAppendElement(interp, rectsList, rectList);
    }
    Tcl_ListObjAppendElement(interp, result, rectsList);
    Tcl_SetObjResult(interp, result);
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
    Tcl_CreateObjCommand(interp, "opencv::optflow::updateMotionHistory", OpencvOptflowUpdateMotionHistory_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::calcMotionGradient", OpencvOptflowCalcMotionGradient_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::calcGlobalOrientation", OpencvOptflowCalcGlobalOrientation_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::optflow::segmentMotion", OpencvOptflowSegmentMotion_Cmd, nullptr, nullptr);

    // Expose enums as TCL variables/constants
    Tcl_SetVar2Ex(interp, "opencv::optflow::GPC_DESCRIPTOR_DCT", nullptr, Tcl_NewIntObj(0), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::GPC_DESCRIPTOR_WHT", nullptr, Tcl_NewIntObj(1), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::INTERP_GEO", nullptr, Tcl_NewIntObj(0), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::INTERP_EPIC", nullptr, Tcl_NewIntObj(1), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::INTERP_RIC", nullptr, Tcl_NewIntObj(2), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::ST_STANDART", nullptr, Tcl_NewIntObj(0), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::ST_BILINEAR", nullptr, Tcl_NewIntObj(1), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::SR_FIXED", nullptr, Tcl_NewIntObj(0), TCL_GLOBAL_ONLY);
    Tcl_SetVar2Ex(interp, "opencv::optflow::SR_CROSS", nullptr, Tcl_NewIntObj(1), TCL_GLOBAL_ONLY);
} 