#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/bioinspired.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::bioinspired;

// Handle management for Retina objects
static std::unordered_map<std::string, Ptr<Retina>> retina_handles;
static int retina_counter = 0;

// TCL: opencv::bioinspired::createRetina -inputSize {width height} ?-colorMode bool? ?-colorSamplingMethod int? ?-useRetinaLogSampling bool? ?-reductionFactor double? ?-samplingStrength double?
TCL_CMD_IMPL(OpencvBioinspiredCreateRetina) {
    std::map<std::string, Tcl_Obj*> args;
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-inputSize {width height} ?-colorMode bool? ?-colorSamplingMethod int? ?-useRetinaLogSampling bool? ?-reductionFactor double? ?-samplingStrength double?");
        return TCL_ERROR;
    }
    // Parse named arguments
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-inputSize")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -inputSize", TCL_STATIC);
        return TCL_ERROR;
    }
    // Parse inputSize
    int width = 0, height = 0;
    Tcl_Obj* sizeList = args["-inputSize"];
    int len = 0;
    Tcl_ListObjLength(interp, sizeList, &len);
    if (len != 2) {
        Tcl_SetResult(interp, (char*)"-inputSize must be a list of two integers", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_Obj* wObj; Tcl_Obj* hObj;
    Tcl_ListObjIndex(interp, sizeList, 0, &wObj);
    Tcl_ListObjIndex(interp, sizeList, 1, &hObj);
    Tcl_GetIntFromObj(interp, wObj, &width);
    Tcl_GetIntFromObj(interp, hObj, &height);
    Size inputSize(width, height);
    // Optional arguments
    int colorMode = 1;
    int colorSamplingMethod = RETINA_COLOR_BAYER;
    int useRetinaLogSampling = 0;
    double reductionFactor = 1.0;
    double samplingStrength = 10.0;
    if (args.count("-colorMode")) Tcl_GetBooleanFromObj(interp, args["-colorMode"], &colorMode);
    if (args.count("-colorSamplingMethod")) Tcl_GetIntFromObj(interp, args["-colorSamplingMethod"], &colorSamplingMethod);
    if (args.count("-useRetinaLogSampling")) Tcl_GetBooleanFromObj(interp, args["-useRetinaLogSampling"], &useRetinaLogSampling);
    if (args.count("-reductionFactor")) Tcl_GetDoubleFromObj(interp, args["-reductionFactor"], &reductionFactor);
    if (args.count("-samplingStrength")) Tcl_GetDoubleFromObj(interp, args["-samplingStrength"], &samplingStrength);
    // Create Retina
    Ptr<Retina> retina = Retina::create(inputSize, colorMode != 0, colorSamplingMethod, useRetinaLogSampling != 0, reductionFactor, samplingStrength);
    std::string handle = "retina_" + std::to_string(++retina_counter);
    retina_handles[handle] = retina;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaRun -handle val -input val
TCL_CMD_IMPL(OpencvBioinspiredRetinaRun) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat input = MatWrapper::GetMatFromObj(interp, args["-input"]);
    it->second->run(input);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetParvo -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetParvo) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat out;
    it->second->getParvo(out);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetMagno -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetMagno) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat out;
    it->second->getMagno(out);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaClearBuffers -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaClearBuffers) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    it->second->clearBuffers();
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetInputSize -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetInputSize) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Size sz = it->second->getInputSize();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.width));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.height));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetOutputSize -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetOutputSize) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Size sz = it->second->getOutputSize();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.width));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(sz.height));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaPrintSetup -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaPrintSetup) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string setup = it->second->printSetup();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(setup.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetParameters -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetParameters) {
    Tcl_SetResult(interp, (char*)"retinaGetParameters not yet implemented (struct conversion needed)", TCL_STATIC);
    return TCL_ERROR;
}

// Skeleton stub command for bioinspired
TCL_CMD_IMPL(OpencvBioinspiredInfo) {
    Tcl_SetResult(interp, (char*)"bioinspired module skeleton loaded. Implement full coverage.", TCL_STATIC);
    return TCL_ERROR;
}

// TCL: opencv::bioinspired::retinaApplyFastToneMapping -handle val -input val
TCL_CMD_IMPL(OpencvBioinspiredRetinaApplyFastToneMapping) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-input")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -input", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat input = MatWrapper::GetMatFromObj(interp, args["-input"]);
    cv::Mat out;
    it->second->applyFastToneMapping(input, out);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetParvoRAW -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetParvoRAW) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat out;
    it->second->getParvoRAW(out);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaGetMagnoRAW -handle val
TCL_CMD_IMPL(OpencvBioinspiredRetinaGetMagnoRAW) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat out;
    it->second->getMagnoRAW(out);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaSetup -handle val -file val
TCL_CMD_IMPL(OpencvBioinspiredRetinaSetup) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-file")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -file", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string file = Tcl_GetString(args["-file"]);
    try {
        it->second->setup(file);
    } catch (const std::exception& e) {
        Tcl_SetResult(interp, (char*)e.what(), TCL_VOLATILE);
        return TCL_ERROR;
    }
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaWrite -handle val -file val
TCL_CMD_IMPL(OpencvBioinspiredRetinaWrite) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-file")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -file", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string file = Tcl_GetString(args["-file"]);
    try {
        it->second->write(file);
    } catch (const std::exception& e) {
        Tcl_SetResult(interp, (char*)e.what(), TCL_VOLATILE);
        return TCL_ERROR;
    }
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaActivateContoursProcessing -handle val -activate val
TCL_CMD_IMPL(OpencvBioinspiredRetinaActivateContoursProcessing) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-activate")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -activate", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int activate = 1;
    Tcl_GetBooleanFromObj(interp, args["-activate"], &activate);
    it->second->activateContoursProcessing(activate != 0);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaActivateMovingContoursProcessing -handle val -activate val
TCL_CMD_IMPL(OpencvBioinspiredRetinaActivateMovingContoursProcessing) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-activate")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -activate", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int activate = 1;
    Tcl_GetBooleanFromObj(interp, args["-activate"], &activate);
    it->second->activateMovingContoursProcessing(activate != 0);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaSetColorSaturation -handle val -saturate val ?-value val?
TCL_CMD_IMPL(OpencvBioinspiredRetinaSetColorSaturation) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle") || !args.count("-saturate")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -saturate", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int saturate = 1;
    Tcl_GetBooleanFromObj(interp, args["-saturate"], &saturate);
    float value = 4.0f;
    if (args.count("-value")) {
        double v;
        Tcl_GetDoubleFromObj(interp, args["-value"], &v);
        value = static_cast<float>(v);
    }
    it->second->setColorSaturation(saturate != 0, value);
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaSetupOPLandIPLParvoChannel -handle val ?-colorMode bool? ?-normaliseOutput bool? ?-photoreceptorsLocalAdaptationSensitivity double? ?-photoreceptorsTemporalConstant double? ?-photoreceptorsSpatialConstant double? ?-horizontalCellsGain double? ?-hcellsTemporalConstant double? ?-hcellsSpatialConstant double? ?-ganglionCellsSensitivity double?
TCL_CMD_IMPL(OpencvBioinspiredRetinaSetupOPLandIPLParvoChannel) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    // Defaults from OpenCV docs
    int colorMode = 1;
    int normaliseOutput = 1;
    double photoreceptorsLocalAdaptationSensitivity = 0.7;
    double photoreceptorsTemporalConstant = 0.5;
    double photoreceptorsSpatialConstant = 0.53;
    double horizontalCellsGain = 0.0;
    double hcellsTemporalConstant = 1.0;
    double hcellsSpatialConstant = 7.0;
    double ganglionCellsSensitivity = 0.7;
    if (args.count("-colorMode")) Tcl_GetBooleanFromObj(interp, args["-colorMode"], &colorMode);
    if (args.count("-normaliseOutput")) Tcl_GetBooleanFromObj(interp, args["-normaliseOutput"], &normaliseOutput);
    if (args.count("-photoreceptorsLocalAdaptationSensitivity")) Tcl_GetDoubleFromObj(interp, args["-photoreceptorsLocalAdaptationSensitivity"], &photoreceptorsLocalAdaptationSensitivity);
    if (args.count("-photoreceptorsTemporalConstant")) Tcl_GetDoubleFromObj(interp, args["-photoreceptorsTemporalConstant"], &photoreceptorsTemporalConstant);
    if (args.count("-photoreceptorsSpatialConstant")) Tcl_GetDoubleFromObj(interp, args["-photoreceptorsSpatialConstant"], &photoreceptorsSpatialConstant);
    if (args.count("-horizontalCellsGain")) Tcl_GetDoubleFromObj(interp, args["-horizontalCellsGain"], &horizontalCellsGain);
    if (args.count("-hcellsTemporalConstant")) Tcl_GetDoubleFromObj(interp, args["-hcellsTemporalConstant"], &hcellsTemporalConstant);
    if (args.count("-hcellsSpatialConstant")) Tcl_GetDoubleFromObj(interp, args["-hcellsSpatialConstant"], &hcellsSpatialConstant);
    if (args.count("-ganglionCellsSensitivity")) Tcl_GetDoubleFromObj(interp, args["-ganglionCellsSensitivity"], &ganglionCellsSensitivity);
    // All arguments except -handle are optional; use defaults if not provided
    try {
        it->second->setupOPLandIPLParvoChannel(
            colorMode != 0,
            normaliseOutput != 0,
            (float)photoreceptorsLocalAdaptationSensitivity,
            (float)photoreceptorsTemporalConstant,
            (float)photoreceptorsSpatialConstant,
            (float)horizontalCellsGain,
            (float)hcellsTemporalConstant,
            (float)hcellsSpatialConstant,
            (float)ganglionCellsSensitivity
        );
    } catch (const std::exception& e) {
        Tcl_SetResult(interp, (char*)e.what(), TCL_VOLATILE);
        return TCL_ERROR;
    }
    return TCL_OK;
}

// TCL: opencv::bioinspired::retinaSetupIPLMagnoChannel -handle val ?-normaliseOutput bool? ?-parasolCells_beta double? ?-parasolCells_tau double? ?-parasolCells_k double? ?-amacrinCellsTemporalCutFrequency double? ?-V0CompressionParameter double? ?-localAdaptintegration_tau double? ?-localAdaptintegration_k double?
TCL_CMD_IMPL(OpencvBioinspiredRetinaSetupIPLMagnoChannel) {
    std::map<std::string, Tcl_Obj*> args;
    for (int i = 1; i + 1 < objc; i += 2) {
        std::string key = Tcl_GetString(objv[i]);
        args[key] = objv[i + 1];
    }
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = retina_handles.find(handle);
    if (it == retina_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid retina handle", TCL_STATIC);
        return TCL_ERROR;
    }
    // Defaults from OpenCV docs
    int normaliseOutput = 1;
    double parasolCells_beta = 0.0;
    double parasolCells_tau = 0.0;
    double parasolCells_k = 7.0;
    double amacrinCellsTemporalCutFrequency = 1.2;
    double V0CompressionParameter = 0.95;
    double localAdaptintegration_tau = 0.0;
    double localAdaptintegration_k = 7.0;
    if (args.count("-normaliseOutput")) Tcl_GetBooleanFromObj(interp, args["-normaliseOutput"], &normaliseOutput);
    if (args.count("-parasolCells_beta")) Tcl_GetDoubleFromObj(interp, args["-parasolCells_beta"], &parasolCells_beta);
    if (args.count("-parasolCells_tau")) Tcl_GetDoubleFromObj(interp, args["-parasolCells_tau"], &parasolCells_tau);
    if (args.count("-parasolCells_k")) Tcl_GetDoubleFromObj(interp, args["-parasolCells_k"], &parasolCells_k);
    if (args.count("-amacrinCellsTemporalCutFrequency")) Tcl_GetDoubleFromObj(interp, args["-amacrinCellsTemporalCutFrequency"], &amacrinCellsTemporalCutFrequency);
    if (args.count("-V0CompressionParameter")) Tcl_GetDoubleFromObj(interp, args["-V0CompressionParameter"], &V0CompressionParameter);
    if (args.count("-localAdaptintegration_tau")) Tcl_GetDoubleFromObj(interp, args["-localAdaptintegration_tau"], &localAdaptintegration_tau);
    if (args.count("-localAdaptintegration_k")) Tcl_GetDoubleFromObj(interp, args["-localAdaptintegration_k"], &localAdaptintegration_k);
    // All arguments except -handle are optional; use defaults if not provided
    try {
        it->second->setupIPLMagnoChannel(
            normaliseOutput != 0,
            (float)parasolCells_beta,
            (float)parasolCells_tau,
            (float)parasolCells_k,
            (float)amacrinCellsTemporalCutFrequency,
            (float)V0CompressionParameter,
            (float)localAdaptintegration_tau,
            (float)localAdaptintegration_k
        );
    } catch (const std::exception& e) {
        Tcl_SetResult(interp, (char*)e.what(), TCL_VOLATILE);
        return TCL_ERROR;
    }
    return TCL_OK;
}

// Registration function for bioinspired commands
extern "C" DLLEXPORT void RegisterBioinspiredCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::createRetina", OpencvBioinspiredCreateRetina_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaRun", OpencvBioinspiredRetinaRun_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetParvo", OpencvBioinspiredRetinaGetParvo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetMagno", OpencvBioinspiredRetinaGetMagno_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaClearBuffers", OpencvBioinspiredRetinaClearBuffers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetInputSize", OpencvBioinspiredRetinaGetInputSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetOutputSize", OpencvBioinspiredRetinaGetOutputSize_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaPrintSetup", OpencvBioinspiredRetinaPrintSetup_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetParameters", OpencvBioinspiredRetinaGetParameters_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaApplyFastToneMapping", OpencvBioinspiredRetinaApplyFastToneMapping_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetParvoRAW", OpencvBioinspiredRetinaGetParvoRAW_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaGetMagnoRAW", OpencvBioinspiredRetinaGetMagnoRAW_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaSetup", OpencvBioinspiredRetinaSetup_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaWrite", OpencvBioinspiredRetinaWrite_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaActivateContoursProcessing", OpencvBioinspiredRetinaActivateContoursProcessing_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaActivateMovingContoursProcessing", OpencvBioinspiredRetinaActivateMovingContoursProcessing_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaSetColorSaturation", OpencvBioinspiredRetinaSetColorSaturation_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaSetupOPLandIPLParvoChannel", OpencvBioinspiredRetinaSetupOPLandIPLParvoChannel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::retinaSetupIPLMagnoChannel", OpencvBioinspiredRetinaSetupIPLMagnoChannel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bioinspired::info", OpencvBioinspiredInfo_Cmd, nullptr, nullptr);
} 