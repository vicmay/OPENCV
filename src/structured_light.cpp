#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/structured_light.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::structured_light;

// Handle management for GrayCodePattern and SinusoidalPattern
static std::unordered_map<std::string, Ptr<GrayCodePattern>> graycode_handles;
static int graycode_counter = 0;
static std::unordered_map<std::string, Ptr<SinusoidalPattern>> sinusoidal_handles;
static int sinusoidal_counter = 0;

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

// Helper: Convert TCL dict to GrayCodePattern::Params
static GrayCodePattern::Params GrayCodeParamsFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    GrayCodePattern::Params params;
    Tcl_DictSearch search; Tcl_Obj *key, *value; int done;
    if (Tcl_DictObjFirst(interp, obj, &search, &key, &value, &done) == TCL_OK) {
        while (!done) {
            std::string k = Tcl_GetString(key);
            if (k == "width") Tcl_GetIntFromObj(interp, value, &params.width);
            else if (k == "height") Tcl_GetIntFromObj(interp, value, &params.height);
            else if (k == "minDisparity") Tcl_GetIntFromObj(interp, value, &params.minDisparity);
            else if (k == "numberOfDisparities") Tcl_GetIntFromObj(interp, value, &params.numberOfDisparities);
            else if (k == "whiteThreshold") Tcl_GetIntFromObj(interp, value, &params.whiteThreshold);
            else if (k == "blackThreshold") Tcl_GetIntFromObj(interp, value, &params.blackThreshold);
            Tcl_DictObjNext(&search, &key, &value, &done);
        }
        Tcl_DictObjDone(&search);
    }
    return params;
}
static Tcl_Obj* GrayCodeParamsToObj(Tcl_Interp* interp, const GrayCodePattern::Params& params) {
    Tcl_Obj* dict = Tcl_NewDictObj();
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("width", -1), Tcl_NewIntObj(params.width));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("height", -1), Tcl_NewIntObj(params.height));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("minDisparity", -1), Tcl_NewIntObj(params.minDisparity));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("numberOfDisparities", -1), Tcl_NewIntObj(params.numberOfDisparities));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("whiteThreshold", -1), Tcl_NewIntObj(params.whiteThreshold));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("blackThreshold", -1), Tcl_NewIntObj(params.blackThreshold));
    return dict;
}
// Helper: Convert TCL dict to SinusoidalPattern::Params
static SinusoidalPattern::Params SinusoidalParamsFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    SinusoidalPattern::Params params;
    Tcl_DictSearch search; Tcl_Obj *key, *value; int done;
    if (Tcl_DictObjFirst(interp, obj, &search, &key, &value, &done) == TCL_OK) {
        while (!done) {
            std::string k = Tcl_GetString(key);
            if (k == "width") Tcl_GetIntFromObj(interp, value, &params.width);
            else if (k == "height") Tcl_GetIntFromObj(interp, value, &params.height);
            else if (k == "nRows") Tcl_GetIntFromObj(interp, value, &params.nRows);
            else if (k == "nCols") Tcl_GetIntFromObj(interp, value, &params.nCols);
            else if (k == "grayCodeNLevels") Tcl_GetIntFromObj(interp, value, &params.grayCodeNLevels);
            else if (k == "sinusoidalNLevels") Tcl_GetIntFromObj(interp, value, &params.sinusoidalNLevels);
            else if (k == "patternType") Tcl_GetIntFromObj(interp, value, &params.patternType);
            Tcl_DictObjNext(&search, &key, &value, &done);
        }
        Tcl_DictObjDone(&search);
    }
    return params;
}
static Tcl_Obj* SinusoidalParamsToObj(Tcl_Interp* interp, const SinusoidalPattern::Params& params) {
    Tcl_Obj* dict = Tcl_NewDictObj();
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("width", -1), Tcl_NewIntObj(params.width));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("height", -1), Tcl_NewIntObj(params.height));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("nRows", -1), Tcl_NewIntObj(params.nRows));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("nCols", -1), Tcl_NewIntObj(params.nCols));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("grayCodeNLevels", -1), Tcl_NewIntObj(params.grayCodeNLevels));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("sinusoidalNLevels", -1), Tcl_NewIntObj(params.sinusoidalNLevels));
    Tcl_DictObjPut(interp, dict, Tcl_NewStringObj("patternType", -1), Tcl_NewIntObj(params.patternType));
    return dict;
}

// TCL: opencv::structuredLight::createGrayCodePattern -params dict
TCL_CMD_IMPL(OpencvStructuredLightCreateGrayCodePattern) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    GrayCodePattern::Params params;
    if (args.count("-params")) params = GrayCodeParamsFromObj(interp, args["-params"]);
    auto ptr = GrayCodePattern::create(params);
    std::string handle = "graycode_" + std::to_string(++graycode_counter);
    graycode_handles[handle] = ptr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::structuredLight::createSinusoidalPattern -params dict
TCL_CMD_IMPL(OpencvStructuredLightCreateSinusoidalPattern) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    SinusoidalPattern::Params params;
    if (args.count("-params")) params = SinusoidalParamsFromObj(interp, args["-params"]);
    auto ptr = SinusoidalPattern::create(params);
    std::string handle = "sinusoidal_" + std::to_string(++sinusoidal_counter);
    sinusoidal_handles[handle] = ptr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternGenerate -handle val
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternGenerate) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    std::vector<cv::Mat> patterns;
    it->second->generate(patterns);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& m : patterns) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, m));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::structuredLight::sinusoidalPatternGenerate -handle val
TCL_CMD_IMPL(OpencvStructuredLightSinusoidalPatternGenerate) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = sinusoidal_handles.find(handle);
    if (it == sinusoidal_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid SinusoidalPattern handle", TCL_STATIC); return TCL_ERROR; }
    std::vector<cv::Mat> patterns;
    it->second->generate(patterns);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& m : patterns) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, m));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternEstimateShadowMasks -handle val -images list
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternEstimateShadowMasks) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-images")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_Obj* imgList = args["-images"];
    int len = 0; Tcl_ListObjLength(interp, imgList, &len);
    std::vector<cv::Mat> images;
    for (int i = 0; i < len; ++i) {
        Tcl_Obj* mObj; Tcl_ListObjIndex(interp, imgList, i, &mObj);
        images.push_back(MatWrapper::GetMatFromObj(interp, mObj));
    }
    cv::Mat shadowMask;
    it->second->estimateShadowMasks(images, shadowMask);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, shadowMask));
    return TCL_OK;
}
// TCL: opencv::structuredLight::sinusoidalPatternUnwrapPhaseMap -handle val -wrappedPhaseMap mat -shadowMask mat
TCL_CMD_IMPL(OpencvStructuredLightSinusoidalPatternUnwrapPhaseMap) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-wrappedPhaseMap") || !args.count("-shadowMask")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = sinusoidal_handles.find(handle);
    if (it == sinusoidal_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid SinusoidalPattern handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat wrappedPhaseMap = MatWrapper::GetMatFromObj(interp, args["-wrappedPhaseMap"]);
    cv::Mat shadowMask = MatWrapper::GetMatFromObj(interp, args["-shadowMask"]);
    cv::Mat unwrappedPhaseMap;
    it->second->unwrapPhaseMap(wrappedPhaseMap, shadowMask, unwrappedPhaseMap);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, unwrappedPhaseMap));
    return TCL_OK;
}
// TCL: opencv::structuredLight::patternComputePhaseMap -handle val -patternImages list -shadowMask mat
TCL_CMD_IMPL(OpencvStructuredLightPatternComputePhaseMap) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-patternImages")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    // Try both handle maps
    auto itg = graycode_handles.find(handle);
    auto its = sinusoidal_handles.find(handle);
    Ptr<StructuredLightPattern> ptr;
    if (itg != graycode_handles.end()) ptr = itg->second;
    else if (its != sinusoidal_handles.end()) ptr = its->second;
    else { Tcl_SetResult(interp, (char*)"Invalid pattern handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_Obj* imgList = args["-patternImages"];
    int len = 0; Tcl_ListObjLength(interp, imgList, &len);
    std::vector<cv::Mat> images;
    for (int i = 0; i < len; ++i) {
        Tcl_Obj* mObj; Tcl_ListObjIndex(interp, imgList, i, &mObj);
        images.push_back(MatWrapper::GetMatFromObj(interp, mObj));
    }
    cv::Mat phaseMap, shadowMask;
    if (args.count("-shadowMask")) shadowMask = MatWrapper::GetMatFromObj(interp, args["-shadowMask"]);
    bool ok = ptr->computePhaseMap(images, phaseMap, shadowMask);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, phaseMap));
    return ok ? TCL_OK : TCL_ERROR;
}
// TCL: opencv::structuredLight::patternGetImagesForShadowMasks -handle val
TCL_CMD_IMPL(OpencvStructuredLightPatternGetImagesForShadowMasks) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    // Try both handle maps
    auto itg = graycode_handles.find(handle);
    auto its = sinusoidal_handles.find(handle);
    Ptr<StructuredLightPattern> ptr;
    if (itg != graycode_handles.end()) ptr = itg->second;
    else if (its != sinusoidal_handles.end()) ptr = its->second;
    else { Tcl_SetResult(interp, (char*)"Invalid pattern handle", TCL_STATIC); return TCL_ERROR; }
    std::vector<cv::Mat> images;
    ptr->getImagesForShadowMasks(images);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& m : images) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, m));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::structuredLight::patternGetDataMask -handle val
TCL_CMD_IMPL(OpencvStructuredLightPatternGetDataMask) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    // Try both handle maps
    auto itg = graycode_handles.find(handle);
    auto its = sinusoidal_handles.find(handle);
    Ptr<StructuredLightPattern> ptr;
    if (itg != graycode_handles.end()) ptr = itg->second;
    else if (its != sinusoidal_handles.end()) ptr = its->second;
    else { Tcl_SetResult(interp, (char*)"Invalid pattern handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat dataMask;
    ptr->getDataMask(dataMask);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dataMask));
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternGetParams -handle val
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternGetParams) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_SetObjResult(interp, GrayCodeParamsToObj(interp, it->second->getParams()));
    return TCL_OK;
}
// TCL: opencv::structuredLight::sinusoidalPatternGetParams -handle val
TCL_CMD_IMPL(OpencvStructuredLightSinusoidalPatternGetParams) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = sinusoidal_handles.find(handle);
    if (it == sinusoidal_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid SinusoidalPattern handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_SetObjResult(interp, SinusoidalParamsToObj(interp, it->second->getParams()));
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternRelease -handle val
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternRelease) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    graycode_handles.erase(handle);
    return TCL_OK;
}
// TCL: opencv::structuredLight::sinusoidalPatternRelease -handle val
TCL_CMD_IMPL(OpencvStructuredLightSinusoidalPatternRelease) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    sinusoidal_handles.erase(handle);
    return TCL_OK;
}
// Registration function
extern "C" DLLEXPORT void RegisterStructuredLightCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::createGrayCodePattern", OpencvStructuredLightCreateGrayCodePattern_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::createSinusoidalPattern", OpencvStructuredLightCreateSinusoidalPattern_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternGenerate", OpencvStructuredLightGrayCodePatternGenerate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::sinusoidalPatternGenerate", OpencvStructuredLightSinusoidalPatternGenerate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternEstimateShadowMasks", OpencvStructuredLightGrayCodePatternEstimateShadowMasks_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::sinusoidalPatternUnwrapPhaseMap", OpencvStructuredLightSinusoidalPatternUnwrapPhaseMap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::patternComputePhaseMap", OpencvStructuredLightPatternComputePhaseMap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::patternGetImagesForShadowMasks", OpencvStructuredLightPatternGetImagesForShadowMasks_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::patternGetDataMask", OpencvStructuredLightPatternGetDataMask_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternGetParams", OpencvStructuredLightGrayCodePatternGetParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::sinusoidalPatternGetParams", OpencvStructuredLightSinusoidalPatternGetParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternRelease", OpencvStructuredLightGrayCodePatternRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::sinusoidalPatternRelease", OpencvStructuredLightSinusoidalPatternRelease_Cmd, nullptr, nullptr);
} 