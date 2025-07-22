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

// Helper: Convert TCL dict to GrayCodePattern::Params (only width, height)
static Ptr<GrayCodePattern::Params> GrayCodeParamsFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    Ptr<GrayCodePattern::Params> params = makePtr<GrayCodePattern::Params>();
    Tcl_DictSearch search; Tcl_Obj *key, *value; int done;
    if (Tcl_DictObjFirst(interp, obj, &search, &key, &value, &done) == TCL_OK) {
        while (!done) {
            std::string k = Tcl_GetString(key);
            if (k == "width") Tcl_GetIntFromObj(interp, value, &params->width);
            else if (k == "height") Tcl_GetIntFromObj(interp, value, &params->height);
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
    return dict;
}
// Helper: Convert TCL dict to SinusoidalPattern::Params (only width, height)
static Ptr<SinusoidalPattern::Params> SinusoidalParamsFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    Ptr<SinusoidalPattern::Params> params = makePtr<SinusoidalPattern::Params>();
    Tcl_DictSearch search; Tcl_Obj *key, *value; int done;
    if (Tcl_DictObjFirst(interp, obj, &search, &key, &value, &done) == TCL_OK) {
        while (!done) {
            std::string k = Tcl_GetString(key);
            if (k == "width") Tcl_GetIntFromObj(interp, value, &params->width);
            else if (k == "height") Tcl_GetIntFromObj(interp, value, &params->height);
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
    return dict;
}

// TCL: opencv::structuredLight::createGrayCodePattern -params dict
TCL_CMD_IMPL(OpencvStructuredLightCreateGrayCodePattern) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    Ptr<GrayCodePattern::Params> params = makePtr<GrayCodePattern::Params>();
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
    Ptr<SinusoidalPattern::Params> params = makePtr<SinusoidalPattern::Params>();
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
// TCL: opencv::structuredLight::grayCodePatternSetWhiteThreshold -handle val -value int
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternSetWhiteThreshold) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-value")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    int value; Tcl_GetIntFromObj(interp, args["-value"], &value);
    it->second->setWhiteThreshold(value);
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternSetBlackThreshold -handle val -value int
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternSetBlackThreshold) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-value")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    int value; Tcl_GetIntFromObj(interp, args["-value"], &value);
    it->second->setBlackThreshold(value);
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternGetWhiteThreshold -handle val
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternGetWhiteThreshold) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_SetObjResult(interp, Tcl_NewIntObj(it->second->getWhiteThreshold()));
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternGetBlackThreshold -handle val
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternGetBlackThreshold) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    Tcl_SetObjResult(interp, Tcl_NewIntObj(it->second->getBlackThreshold()));
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternGetImagesForShadowMasks -handle val
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternGetImagesForShadowMasks) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = graycode_handles.find(handle);
    if (it == graycode_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid GrayCodePattern handle", TCL_STATIC); return TCL_ERROR; }
    std::vector<cv::Mat> images;
    it->second->getImagesForShadowMasks(images);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& m : images) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, m));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TCL: opencv::structuredLight::grayCodePatternGetDataMask -handle val -images list
TCL_CMD_IMPL(OpencvStructuredLightGrayCodePatternGetDataMask) {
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
    cv::Mat dataMask;
    it->second->getDataMask(images, dataMask);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dataMask));
    return TCL_OK;
}
// TCL: opencv::structuredLight::sinusoidalPatternUnwrapPhaseMap -handle val -wrappedPhaseMap mat -camSize {w h} ?-shadowMask mat?
TCL_CMD_IMPL(OpencvStructuredLightSinusoidalPatternUnwrapPhaseMap) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-wrappedPhaseMap") || !args.count("-camSize")) { Tcl_SetResult(interp, (char*)"Missing required arguments", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = sinusoidal_handles.find(handle);
    if (it == sinusoidal_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid SinusoidalPattern handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat wrappedPhaseMap = MatWrapper::GetMatFromObj(interp, args["-wrappedPhaseMap"]);
    Tcl_Obj* sizeList = args["-camSize"];
    int len = 0; Tcl_ListObjLength(interp, sizeList, &len);
    if (len != 2) { Tcl_SetResult(interp, (char*)"-camSize must be a list of two integers", TCL_STATIC); return TCL_ERROR; }
    Tcl_Obj* wObj; Tcl_Obj* hObj;
    Tcl_ListObjIndex(interp, sizeList, 0, &wObj);
    Tcl_ListObjIndex(interp, sizeList, 1, &hObj);
    int w = 0, h = 0;
    Tcl_GetIntFromObj(interp, wObj, &w);
    Tcl_GetIntFromObj(interp, hObj, &h);
    cv::Size camSize(w, h);
    cv::Mat unwrappedPhaseMap;
    if (args.count("-shadowMask")) {
        cv::Mat shadowMask = MatWrapper::GetMatFromObj(interp, args["-shadowMask"]);
        it->second->unwrapPhaseMap(wrappedPhaseMap, unwrappedPhaseMap, camSize, shadowMask);
    } else {
        it->second->unwrapPhaseMap(wrappedPhaseMap, unwrappedPhaseMap, camSize);
    }
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, unwrappedPhaseMap));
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
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternSetWhiteThreshold", OpencvStructuredLightGrayCodePatternSetWhiteThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternSetBlackThreshold", OpencvStructuredLightGrayCodePatternSetBlackThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternGetWhiteThreshold", OpencvStructuredLightGrayCodePatternGetWhiteThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternGetBlackThreshold", OpencvStructuredLightGrayCodePatternGetBlackThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternGetImagesForShadowMasks", OpencvStructuredLightGrayCodePatternGetImagesForShadowMasks_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternGetDataMask", OpencvStructuredLightGrayCodePatternGetDataMask_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::sinusoidalPatternUnwrapPhaseMap", OpencvStructuredLightSinusoidalPatternUnwrapPhaseMap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::grayCodePatternRelease", OpencvStructuredLightGrayCodePatternRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredLight::sinusoidalPatternRelease", OpencvStructuredLightSinusoidalPatternRelease_Cmd, nullptr, nullptr);
} 