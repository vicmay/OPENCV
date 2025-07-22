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
} 