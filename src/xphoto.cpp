#include "opencv_tcl.h"
#include <opencv2/xphoto.hpp>
#include <opencv2/xphoto/bm3d_image_denoising.hpp>
#include <opencv2/xphoto/dct_image_denoising.hpp>
#include <opencv2/xphoto/inpainting.hpp>
#include <opencv2/xphoto/oilpainting.hpp>
#include <opencv2/xphoto/tonemap.hpp>
#include <opencv2/xphoto/white_balance.hpp>
#include "handles.h"

using namespace cv;
using namespace cv::xphoto;

// Helper: parse named arguments for bm3dDenoising
static int parseBm3dArgs(Tcl_Interp* interp, int objc, Tcl_Obj *const objv[], std::map<std::string, Tcl_Obj*>& args) {
    for (int i = 1; i < objc; i += 2) {
        if (i+1 >= objc) {
            Tcl_SetResult(interp, (char*)"Missing value for argument", TCL_STATIC);
            return TCL_ERROR;
        }
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i+1];
    }
    return TCL_OK;
}

// TCL: xphoto::bm3dDenoising
int XphotoBm3dDenoising_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "src dst ?-h val? ...");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parseBm3dArgs(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    // Required
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[1]));
    std::string dstStep1Handle = Tcl_GetString(objv[2]);
    // Optional
    float h = 1;
    int templateWindowSize = 4, searchWindowSize = 16, blockMatchingStep1 = 2500, blockMatchingStep2 = 400, groupSize = 8, slidingStep = 1, normType = cv::NORM_L2, step = cv::xphoto::BM3D_STEPALL, transformType = cv::xphoto::HAAR;
    float beta = 2.0f;
    std::string dstStep2Handle;
    for (auto& kv : args) {
        std::string k = kv.first;
        if (k == "-h") { double v; Tcl_GetDoubleFromObj(interp, kv.second, &v); h = (float)v; }
        else if (k == "-templateWindowSize") Tcl_GetIntFromObj(interp, kv.second, &templateWindowSize);
        else if (k == "-searchWindowSize") Tcl_GetIntFromObj(interp, kv.second, &searchWindowSize);
        else if (k == "-blockMatchingStep1") Tcl_GetIntFromObj(interp, kv.second, &blockMatchingStep1);
        else if (k == "-blockMatchingStep2") Tcl_GetIntFromObj(interp, kv.second, &blockMatchingStep2);
        else if (k == "-groupSize") Tcl_GetIntFromObj(interp, kv.second, &groupSize);
        else if (k == "-slidingStep") Tcl_GetIntFromObj(interp, kv.second, &slidingStep);
        else if (k == "-beta") { double v; Tcl_GetDoubleFromObj(interp, kv.second, &v); beta = (float)v; }
        else if (k == "-normType") Tcl_GetIntFromObj(interp, kv.second, &normType);
        else if (k == "-step") Tcl_GetIntFromObj(interp, kv.second, &step);
        else if (k == "-transformType") Tcl_GetIntFromObj(interp, kv.second, &transformType);
        else if (k == "-dstStep2") dstStep2Handle = Tcl_GetString(kv.second);
    }
    cv::Mat dstStep1, dstStep2;
    if (!dstStep2Handle.empty()) {
        bm3dDenoising(src, dstStep1, dstStep2, h, templateWindowSize, searchWindowSize, blockMatchingStep1, blockMatchingStep2, groupSize, slidingStep, beta, normType, step, transformType);
        opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dstStep1));
        opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dstStep2));
    } else {
        bm3dDenoising(src, dstStep1, h, templateWindowSize, searchWindowSize, blockMatchingStep1, blockMatchingStep2, groupSize, slidingStep, beta, normType, step, transformType);
        opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dstStep1));
    }
    return TCL_OK;
}

// TCL: xphoto::dctDenoising
int XphotoDctDenoising_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src dst sigma ?-psize val?");
        return TCL_ERROR;
    }
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[1]));
    std::string dstHandle = Tcl_GetString(objv[2]);
    double sigma;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &sigma) != TCL_OK) return TCL_ERROR;
    int psize = 16;
    for (int i = 4; i+1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        if (key == "-psize") Tcl_GetIntFromObj(interp, objv[i+1], &psize);
    }
    cv::Mat dst;
    dctDenoising(src, dst, sigma, psize);
    opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dst));
    return TCL_OK;
}

// TCL: xphoto::inpaint
int XphotoInpaint_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src mask dst -algorithmType val");
        return TCL_ERROR;
    }
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[1]));
    auto mask = *opencv_tcl::get_mat(Tcl_GetString(objv[2]));
    std::string dstHandle = Tcl_GetString(objv[3]);
    int algorithmType = cv::xphoto::INPAINT_SHIFTMAP;
    for (int i = 4; i+1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        if (key == "-algorithmType") Tcl_GetIntFromObj(interp, objv[i+1], &algorithmType);
    }
    cv::Mat dst;
    inpaint(src, mask, dst, algorithmType);
    opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dst));
    return TCL_OK;
}

// TCL: xphoto::oilPainting
int XphotoOilPainting_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src dst size dynRatio ?-code val?");
        return TCL_ERROR;
    }
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[1]));
    std::string dstHandle = Tcl_GetString(objv[2]);
    int size, dynRatio, code = -1;
    if (Tcl_GetIntFromObj(interp, objv[3], &size) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &dynRatio) != TCL_OK) return TCL_ERROR;
    for (int i = 5; i+1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        if (key == "-code") Tcl_GetIntFromObj(interp, objv[i+1], &code);
    }
    cv::Mat dst;
    if (code == -1) oilPainting(src, dst, size, dynRatio);
    else oilPainting(src, dst, size, dynRatio, code);
    opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dst));
    return TCL_OK;
}

// TCL: xphoto::applyChannelGains
int XphotoApplyChannelGains_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "src dst gainB gainG gainR");
        return TCL_ERROR;
    }
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[1]));
    std::string dstHandle = Tcl_GetString(objv[2]);
    double gainB, gainG, gainR;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &gainB) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[4], &gainG) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[5], &gainR) != TCL_OK) return TCL_ERROR;
    cv::Mat dst;
    applyChannelGains(src, dst, (float)gainB, (float)gainG, (float)gainR);
    opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dst));
    return TCL_OK;
}

// Handle management for WhiteBalancer and derived classes
static std::map<std::string, cv::Ptr<WhiteBalancer>>& getWhiteBalancerMap() {
    static std::map<std::string, cv::Ptr<WhiteBalancer>> m;
    return m;
}
static std::string newWhiteBalancerHandle(const std::string& prefix, cv::Ptr<WhiteBalancer> ptr) {
    static int counter = 1;
    std::string handle = prefix + std::to_string(counter++);
    getWhiteBalancerMap()[handle] = ptr;
    return handle;
}
static cv::Ptr<WhiteBalancer> getWhiteBalancer(const std::string& handle) {
    auto it = getWhiteBalancerMap().find(handle);
    if (it == getWhiteBalancerMap().end()) return nullptr;
    return it->second;
}
static void removeWhiteBalancer(const std::string& handle) {
    getWhiteBalancerMap().erase(handle);
}
// TCL: xphoto::createSimpleWB
int XphotoCreateSimpleWB_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    auto ptr = createSimpleWB();
    std::string handle = newWhiteBalancerHandle("simplewb_", ptr);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: xphoto::createGrayworldWB
int XphotoCreateGrayworldWB_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    auto ptr = createGrayworldWB();
    std::string handle = newWhiteBalancerHandle("grayworldwb_", ptr);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: xphoto::createLearningBasedWB
int XphotoCreateLearningBasedWB_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    std::string modelPath;
    if (objc > 1) modelPath = Tcl_GetString(objv[1]);
    auto ptr = createLearningBasedWB(modelPath);
    std::string handle = newWhiteBalancerHandle("learningbasedwb_", ptr);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: xphoto::whiteBalancerBalanceWhite
int XphotoWhiteBalancerBalanceWhite_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "wbHandle src dst");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto wb = getWhiteBalancer(handle);
    if (!wb) { Tcl_SetResult(interp, (char*)"Invalid white balancer handle", TCL_STATIC); return TCL_ERROR; }
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[2]));
    std::string dstHandle = Tcl_GetString(objv[3]);
    cv::Mat dst;
    wb->balanceWhite(src, dst);
    opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dst));
    return TCL_OK;
}
// TCL: xphoto::simpleWBGet/Set methods
#define WB_GETSET_FLOAT_CMD(NAME, GET, SET) \
int Xphoto##NAME##_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) { \
    if (objc < 2) { Tcl_WrongNumArgs(interp, 1, objv, "wbHandle ?val?"); return TCL_ERROR; } \
    std::string handle = Tcl_GetString(objv[1]); \
    auto wb = getWhiteBalancer(handle); \
    if (!wb) { Tcl_SetResult(interp, (char*)"Invalid white balancer handle", TCL_STATIC); return TCL_ERROR; } \
    auto ptr = dynamic_cast<SimpleWB*>(wb.get()); \
    if (!ptr) { Tcl_SetResult(interp, (char*)"Not a SimpleWB handle", TCL_STATIC); return TCL_ERROR; } \
    if (objc == 2) { Tcl_SetObjResult(interp, Tcl_NewDoubleObj(ptr->GET())); return TCL_OK; } \
    double v; if (Tcl_GetDoubleFromObj(interp, objv[2], &v) != TCL_OK) return TCL_ERROR; \
    ptr->SET((float)v); return TCL_OK; }
WB_GETSET_FLOAT_CMD(SimpleWBGetInputMin, getInputMin, setInputMin)
WB_GETSET_FLOAT_CMD(SimpleWBGetInputMax, getInputMax, setInputMax)
WB_GETSET_FLOAT_CMD(SimpleWBGetOutputMin, getOutputMin, setOutputMin)
WB_GETSET_FLOAT_CMD(SimpleWBGetOutputMax, getOutputMax, setOutputMax)
WB_GETSET_FLOAT_CMD(SimpleWBGetP, getP, setP)
// TCL: xphoto::grayworldWBGet/SetSaturationThreshold
int XphotoGrayworldWBGetSetSaturationThreshold_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 2) { Tcl_WrongNumArgs(interp, 1, objv, "wbHandle ?val?"); return TCL_ERROR; }
    std::string handle = Tcl_GetString(objv[1]);
    auto wb = getWhiteBalancer(handle);
    if (!wb) { Tcl_SetResult(interp, (char*)"Invalid white balancer handle", TCL_STATIC); return TCL_ERROR; }
    auto ptr = dynamic_cast<GrayworldWB*>(wb.get());
    if (!ptr) { Tcl_SetResult(interp, (char*)"Not a GrayworldWB handle", TCL_STATIC); return TCL_ERROR; }
    if (objc == 2) { Tcl_SetObjResult(interp, Tcl_NewDoubleObj(ptr->getSaturationThreshold())); return TCL_OK; }
    double v; if (Tcl_GetDoubleFromObj(interp, objv[2], &v) != TCL_OK) return TCL_ERROR;
    ptr->setSaturationThreshold((float)v); return TCL_OK;
}
// TCL: xphoto::learningBasedWBGet/SetRangeMaxVal, Get/SetSaturationThreshold, Get/SetHistBinNum
int XphotoLearningBasedWBGetSetRangeMaxVal_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 2) { Tcl_WrongNumArgs(interp, 1, objv, "wbHandle ?val?"); return TCL_ERROR; }
    std::string handle = Tcl_GetString(objv[1]);
    auto wb = getWhiteBalancer(handle);
    if (!wb) { Tcl_SetResult(interp, (char*)"Invalid white balancer handle", TCL_STATIC); return TCL_ERROR; }
    auto ptr = dynamic_cast<LearningBasedWB*>(wb.get());
    if (!ptr) { Tcl_SetResult(interp, (char*)"Not a LearningBasedWB handle", TCL_STATIC); return TCL_ERROR; }
    if (objc == 2) { Tcl_SetObjResult(interp, Tcl_NewIntObj(ptr->getRangeMaxVal())); return TCL_OK; }
    int v; if (Tcl_GetIntFromObj(interp, objv[2], &v) != TCL_OK) return TCL_ERROR;
    ptr->setRangeMaxVal(v); return TCL_OK;
}
int XphotoLearningBasedWBGetSetSaturationThreshold_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 2) { Tcl_WrongNumArgs(interp, 1, objv, "wbHandle ?val?"); return TCL_ERROR; }
    std::string handle = Tcl_GetString(objv[1]);
    auto wb = getWhiteBalancer(handle);
    if (!wb) { Tcl_SetResult(interp, (char*)"Invalid white balancer handle", TCL_STATIC); return TCL_ERROR; }
    auto ptr = dynamic_cast<LearningBasedWB*>(wb.get());
    if (!ptr) { Tcl_SetResult(interp, (char*)"Not a LearningBasedWB handle", TCL_STATIC); return TCL_ERROR; }
    if (objc == 2) { Tcl_SetObjResult(interp, Tcl_NewDoubleObj(ptr->getSaturationThreshold())); return TCL_OK; }
    double v; if (Tcl_GetDoubleFromObj(interp, objv[2], &v) != TCL_OK) return TCL_ERROR;
    ptr->setSaturationThreshold((float)v); return TCL_OK;
}
int XphotoLearningBasedWBGetSetHistBinNum_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc < 2) { Tcl_WrongNumArgs(interp, 1, objv, "wbHandle ?val?"); return TCL_ERROR; }
    std::string handle = Tcl_GetString(objv[1]);
    auto wb = getWhiteBalancer(handle);
    if (!wb) { Tcl_SetResult(interp, (char*)"Invalid white balancer handle", TCL_STATIC); return TCL_ERROR; }
    auto ptr = dynamic_cast<LearningBasedWB*>(wb.get());
    if (!ptr) { Tcl_SetResult(interp, (char*)"Not a LearningBasedWB handle", TCL_STATIC); return TCL_ERROR; }
    if (objc == 2) { Tcl_SetObjResult(interp, Tcl_NewIntObj(ptr->getHistBinNum())); return TCL_OK; }
    int v; if (Tcl_GetIntFromObj(interp, objv[2], &v) != TCL_OK) return TCL_ERROR;
    ptr->setHistBinNum(v); return TCL_OK;
}
// TCL: xphoto::learningBasedWBExtractSimpleFeatures
int XphotoLearningBasedWBExtractSimpleFeatures_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "wbHandle src dst");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto wb = getWhiteBalancer(handle);
    if (!wb) { Tcl_SetResult(interp, (char*)"Invalid white balancer handle", TCL_STATIC); return TCL_ERROR; }
    auto ptr = dynamic_cast<LearningBasedWB*>(wb.get());
    if (!ptr) { Tcl_SetResult(interp, (char*)"Not a LearningBasedWB handle", TCL_STATIC); return TCL_ERROR; }
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[2]));
    std::string dstHandle = Tcl_GetString(objv[3]);
    cv::Mat dst;
    ptr->extractSimpleFeatures(src, dst);
    opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dst));
    return TCL_OK;
}

// Handle management for TonemapDurand
static std::map<std::string, cv::Ptr<TonemapDurand>>& getTonemapDurandMap() {
    static std::map<std::string, cv::Ptr<TonemapDurand>> m;
    return m;
}
static std::string newTonemapDurandHandle(cv::Ptr<TonemapDurand> ptr) {
    static int counter = 1;
    std::string handle = "tonemapdurand_" + std::to_string(counter++);
    getTonemapDurandMap()[handle] = ptr;
    return handle;
}
static cv::Ptr<TonemapDurand> getTonemapDurand(const std::string& handle) {
    auto it = getTonemapDurandMap().find(handle);
    if (it == getTonemapDurandMap().end()) return nullptr;
    return it->second;
}
static void removeTonemapDurand(const std::string& handle) {
    getTonemapDurandMap().erase(handle);
}
// TCL: xphoto::createTonemapDurand
int XphotoCreateTonemapDurand_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    float gamma = 1.0f, contrast = 4.0f, saturation = 1.0f, sigmaColor = 2.0f, sigmaSpace = 2.0f;
    for (int i = 1; i+1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        double v;
        if (key == "-gamma") { Tcl_GetDoubleFromObj(interp, objv[i+1], &v); gamma = (float)v; }
        else if (key == "-contrast") { Tcl_GetDoubleFromObj(interp, objv[i+1], &v); contrast = (float)v; }
        else if (key == "-saturation") { Tcl_GetDoubleFromObj(interp, objv[i+1], &v); saturation = (float)v; }
        else if (key == "-sigmaColor") { Tcl_GetDoubleFromObj(interp, objv[i+1], &v); sigmaColor = (float)v; }
        else if (key == "-sigmaSpace") { Tcl_GetDoubleFromObj(interp, objv[i+1], &v); sigmaSpace = (float)v; }
    }
    auto ptr = createTonemapDurand(gamma, contrast, saturation, sigmaColor, sigmaSpace);
    std::string handle = newTonemapDurandHandle(ptr);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: xphoto::tonemapDurandProcess
int XphotoTonemapDurandProcess_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "handle src dst");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto ptr = getTonemapDurand(handle);
    if (!ptr) { Tcl_SetResult(interp, (char*)"Invalid TonemapDurand handle", TCL_STATIC); return TCL_ERROR; }
    auto src = *opencv_tcl::get_mat(Tcl_GetString(objv[2]));
    std::string dstHandle = Tcl_GetString(objv[3]);
    cv::Mat dst;
    ptr->process(src, dst);
    opencv_tcl::new_mat_handle(std::make_shared<cv::Mat>(dst));
    return TCL_OK;
}
#define TONEMAP_DURAND_GETSET_FLOAT_CMD(NAME, GET, SET) \
int XphotoTonemapDurand##NAME##_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj *const objv[]) { \
    if (objc < 2) { Tcl_WrongNumArgs(interp, 1, objv, "handle ?val?"); return TCL_ERROR; } \
    std::string handle = Tcl_GetString(objv[1]); \
    auto ptr = getTonemapDurand(handle); \
    if (!ptr) { Tcl_SetResult(interp, (char*)"Invalid TonemapDurand handle", TCL_STATIC); return TCL_ERROR; } \
    if (objc == 2) { Tcl_SetObjResult(interp, Tcl_NewDoubleObj(ptr->GET())); return TCL_OK; } \
    double v; if (Tcl_GetDoubleFromObj(interp, objv[2], &v) != TCL_OK) return TCL_ERROR; \
    ptr->SET((float)v); return TCL_OK; }
TONEMAP_DURAND_GETSET_FLOAT_CMD(GetSaturation, getSaturation, setSaturation)
TONEMAP_DURAND_GETSET_FLOAT_CMD(GetContrast, getContrast, setContrast)
TONEMAP_DURAND_GETSET_FLOAT_CMD(GetSigmaSpace, getSigmaSpace, setSigmaSpace)
TONEMAP_DURAND_GETSET_FLOAT_CMD(GetSigmaColor, getSigmaColor, setSigmaColor)

// Registration function for all xphoto commands
extern "C" DLLEXPORT void RegisterXphotoCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::xphoto::bm3dDenoising", XphotoBm3dDenoising_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::dctDenoising", XphotoDctDenoising_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::inpaint", XphotoInpaint_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::oilPainting", XphotoOilPainting_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::applyChannelGains", XphotoApplyChannelGains_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::createSimpleWB", XphotoCreateSimpleWB_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::createGrayworldWB", XphotoCreateGrayworldWB_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::createLearningBasedWB", XphotoCreateLearningBasedWB_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::whiteBalancerBalanceWhite", XphotoWhiteBalancerBalanceWhite_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::simpleWBGetInputMin", XphotoSimpleWBGetInputMin_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::simpleWBGetInputMax", XphotoSimpleWBGetInputMax_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::simpleWBGetOutputMin", XphotoSimpleWBGetOutputMin_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::simpleWBGetOutputMax", XphotoSimpleWBGetOutputMax_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::simpleWBGetP", XphotoSimpleWBGetP_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::grayworldWBGetSaturationThreshold", XphotoGrayworldWBGetSetSaturationThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::learningBasedWBGetSetRangeMaxVal", XphotoLearningBasedWBGetSetRangeMaxVal_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::learningBasedWBGetSaturationThreshold", XphotoLearningBasedWBGetSetSaturationThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::learningBasedWBGetSetHistBinNum", XphotoLearningBasedWBGetSetHistBinNum_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::learningBasedWBExtractSimpleFeatures", XphotoLearningBasedWBExtractSimpleFeatures_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::createTonemapDurand", XphotoCreateTonemapDurand_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::tonemapDurandProcess", XphotoTonemapDurandProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::tonemapDurandGetSaturation", XphotoTonemapDurandGetSaturation_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::tonemapDurandGetContrast", XphotoTonemapDurandGetContrast_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::tonemapDurandGetSigmaSpace", XphotoTonemapDurandGetSigmaSpace_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::xphoto::tonemapDurandGetSigmaColor", XphotoTonemapDurandGetSigmaColor_Cmd, nullptr, nullptr);
} 