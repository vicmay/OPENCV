#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/text.hpp>
#include <unordered_map>
#include <string>

using namespace cv;
using namespace cv::text;

// Handle management for text module objects
static std::unordered_map<std::string, Ptr<ERFilter>> erfilter_handles;
static std::unordered_map<std::string, Ptr<OCRTesseract>> ocrtesseract_handles;
static std::unordered_map<std::string, Ptr<OCRHMMDecoder>> ocrhmm_handles;
static std::unordered_map<std::string, Ptr<OCRBeamSearchDecoder>> ocrbeam_handles;
static std::unordered_map<std::string, Ptr<TextDetector>> textdetector_handles;
static std::unordered_map<std::string, Ptr<TextDetectorCNN>> textdetectorcnn_handles;
static int erfilter_counter = 0, ocrtesseract_counter = 0, ocrhmm_counter = 0, ocrbeam_counter = 0, textdetector_counter = 0, textdetectorcnn_counter = 0;

// Helper: parse named arguments (add if not present)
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

// TCL: opencv::text::createERFilterNM1 -filename val
TCL_CMD_IMPL(OpencvTextCreateERFilterNM1) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    auto er = createERFilterNM1(filename, 1, 0.00025f, 0.13f, 0.4f, true, 0.1f);
    std::string handle = "erfilternm1_" + std::to_string(++erfilter_counter);
    erfilter_handles[handle] = er;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::text::createOCRTesseract
TCL_CMD_IMPL(OpencvTextCreateOCRTesseract) {
    auto ocr = OCRTesseract::create();
    std::string handle = "ocrtess_" + std::to_string(++ocrtesseract_counter);
    ocrtesseract_handles[handle] = ocr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::text::createOCRHMMDecoder -filename val -transition val -emission val -mode val -classifier val
TCL_CMD_IMPL(OpencvTextCreateOCRHMMDecoder) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename") || !args.count("-transition") || !args.count("-emission") || !args.count("-mode") || !args.count("-classifier")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -filename -transition -emission -mode -classifier", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    cv::Mat transition = MatWrapper::GetMatFromObj(interp, args["-transition"]);
    cv::Mat emission = MatWrapper::GetMatFromObj(interp, args["-emission"]);
    int mode, classifier;
    Tcl_GetIntFromObj(interp, args["-mode"], &mode);
    Tcl_GetIntFromObj(interp, args["-classifier"], &classifier);
    auto ocr = OCRHMMDecoder::create(filename, "", transition, emission, mode, classifier);
    std::string handle = "ocrhmm_" + std::to_string(++ocrhmm_counter);
    ocrhmm_handles[handle] = ocr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::text::createOCRBeamSearchDecoder -filename val -transition val -emission val -mode val -classifier val
TCL_CMD_IMPL(OpencvTextCreateOCRBeamSearchDecoder) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename") || !args.count("-transition") || !args.count("-emission") || !args.count("-mode") || !args.count("-classifier")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -filename -transition -emission -mode -classifier", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    cv::Mat transition = MatWrapper::GetMatFromObj(interp, args["-transition"]);
    cv::Mat emission = MatWrapper::GetMatFromObj(interp, args["-emission"]);
    int mode, classifier;
    Tcl_GetIntFromObj(interp, args["-mode"], &mode);
    Tcl_GetIntFromObj(interp, args["-classifier"], &classifier);
    auto ocr = OCRBeamSearchDecoder::create(filename, "", transition, emission, (cv::text::decoder_mode)mode, classifier);
    std::string handle = "ocrbeam_" + std::to_string(++ocrbeam_counter);
    ocrbeam_handles[handle] = ocr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::text::createTextDetector (not available in OpenCV 4.6.0)
TCL_CMD_IMPL(OpencvTextCreateTextDetector) {
    Tcl_SetResult(interp, (char*)"TextDetector::create is not available in OpenCV 4.6.0", TCL_STATIC);
    return TCL_ERROR;
}
// TCL: opencv::text::createTextDetectorCNN
TCL_CMD_IMPL(OpencvTextCreateTextDetectorCNN) {
    // TODO: implement full argument parsing and creation
    auto det = TextDetectorCNN::create("", "");
    std::string handle = "textdetcnn_" + std::to_string(++textdetectorcnn_counter);
    textdetectorcnn_handles[handle] = det;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// ERFilter: run, set/get parameters
TCL_CMD_IMPL(OpencvTextERFilterRun) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = erfilter_handles.find(handle);
    if (it == erfilter_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid ERFilter handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::vector<cv::text::ERStat> regions;
    it->second->run(image, regions);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& er : regions) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(er.rect.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(er.rect.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(er.rect.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(er.rect.height));
        Tcl_ListObjAppendElement(interp, result, rectList);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// OCRTesseract: run
TCL_CMD_IMPL(OpencvTextOCRTesseractRun) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = ocrtesseract_handles.find(handle);
    if (it == ocrtesseract_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid OCRTesseract handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::string output;
    it->second->run(image, output);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(output.c_str(), -1));
    return TCL_OK;
}
// OCRHMMDecoder: run
TCL_CMD_IMPL(OpencvTextOCRHMMDecoderRun) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = ocrhmm_handles.find(handle);
    if (it == ocrhmm_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid OCRHMMDecoder handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::string output;
    it->second->run(image, output);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(output.c_str(), -1));
    return TCL_OK;
}
// OCRBeamSearchDecoder: run
TCL_CMD_IMPL(OpencvTextOCRBeamSearchDecoderRun) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = ocrbeam_handles.find(handle);
    if (it == ocrbeam_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid OCRBeamSearchDecoder handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::string output;
    it->second->run(image, output);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(output.c_str(), -1));
    return TCL_OK;
}
// TextDetector: detect
TCL_CMD_IMPL(OpencvTextTextDetectorDetect) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = textdetector_handles.find(handle);
    if (it == textdetector_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid TextDetector handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::vector<cv::Rect> detections;
    std::vector<float> confidences;
    it->second->detect(image, detections, confidences);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& r : detections) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.height));
        Tcl_ListObjAppendElement(interp, result, rectList);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// TextDetectorCNN: detect
TCL_CMD_IMPL(OpencvTextTextDetectorCNNDetect) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = textdetectorcnn_handles.find(handle);
    if (it == textdetectorcnn_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid TextDetectorCNN handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::vector<cv::Rect> detections;
    std::vector<float> confidences;
    it->second->detect(image, detections, confidences);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& r : detections) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.height));
        Tcl_ListObjAppendElement(interp, result, rectList);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// computeNMChannels
TCL_CMD_IMPL(OpencvTextComputeNMChannels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -image", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::vector<cv::Mat> channels;
    computeNMChannels(image, channels);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& ch : channels) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, ch));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// erGrouping
TCL_CMD_IMPL(OpencvTextErGrouping) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-channels") || !args.count("-regions")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -image -channels -regions", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    // For simplicity, only support single channel and region for now
    cv::Mat channel = MatWrapper::GetMatFromObj(interp, args["-channels"]);
    std::vector<std::vector<cv::Point>> regions; // Not implemented: need TCL->C++ conversion
    std::vector<cv::Rect> groups_rects;
    // TODO: parse regions from TCL list
    erGrouping(image, channel, regions, groups_rects);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& r : groups_rects) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.height));
        Tcl_ListObjAppendElement(interp, result, rectList);
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// createOCRHMMTransitionsTable
TCL_CMD_IMPL(OpencvTextCreateOCRHMMTransitionsTable) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-vocabulary") || !args.count("-lexicon")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -vocabulary -lexicon", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string vocabulary = Tcl_GetString(args["-vocabulary"]);
    Tcl_Obj* lexiconList = args["-lexicon"];
    int lexLen;
    Tcl_ListObjLength(interp, lexiconList, &lexLen);
    std::vector<std::string> lexicon;
    for (int i = 0; i < lexLen; ++i) {
        Tcl_Obj* wordObj;
        Tcl_ListObjIndex(interp, lexiconList, i, &wordObj);
        lexicon.push_back(Tcl_GetString(wordObj));
    }
    cv::Mat transitions = createOCRHMMTransitionsTable(vocabulary, lexicon);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, transitions));
    return TCL_OK;
}
// loadOCRHMMClassifier
TCL_CMD_IMPL(OpencvTextLoadOCRHMMClassifier) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename") || !args.count("-classifier")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -filename -classifier", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    int classifier;
    Tcl_GetIntFromObj(interp, args["-classifier"], &classifier);
    auto cb = loadOCRHMMClassifier(filename, classifier);
    // Return pointer as wide int (for advanced use)
    Tcl_SetObjResult(interp, Tcl_NewWideIntObj(reinterpret_cast<Tcl_WideInt>(cb.get())));
    return TCL_OK;
}
// loadOCRHMMClassifierCNN
TCL_CMD_IMPL(OpencvTextLoadOCRHMMClassifierCNN) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    auto cb = loadOCRHMMClassifierCNN(filename);
    Tcl_SetObjResult(interp, Tcl_NewWideIntObj(reinterpret_cast<Tcl_WideInt>(cb.get())));
    return TCL_OK;
}
// loadOCRHMMClassifierNM
TCL_CMD_IMPL(OpencvTextLoadOCRHMMClassifierNM) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    auto cb = loadOCRHMMClassifierNM(filename);
    Tcl_SetObjResult(interp, Tcl_NewWideIntObj(reinterpret_cast<Tcl_WideInt>(cb.get())));
    return TCL_OK;
}
// loadOCRBeamSearchClassifierCNN
TCL_CMD_IMPL(OpencvTextLoadOCRBeamSearchClassifierCNN) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    auto cb = loadOCRBeamSearchClassifierCNN(filename);
    Tcl_SetObjResult(interp, Tcl_NewWideIntObj(reinterpret_cast<Tcl_WideInt>(cb.get())));
    return TCL_OK;
}

// Registration function for text commands (add new commands)
extern "C" DLLEXPORT void RegisterTextCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::text::createERFilterNM1", OpencvTextCreateERFilterNM1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createOCRTesseract", OpencvTextCreateOCRTesseract_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createOCRHMMDecoder", OpencvTextCreateOCRHMMDecoder_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createOCRBeamSearchDecoder", OpencvTextCreateOCRBeamSearchDecoder_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createTextDetector", OpencvTextCreateTextDetector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createTextDetectorCNN", OpencvTextCreateTextDetectorCNN_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::erFilterRun", OpencvTextERFilterRun_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::ocrTesseractRun", OpencvTextOCRTesseractRun_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::ocrHMMDecoderRun", OpencvTextOCRHMMDecoderRun_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::ocrBeamSearchDecoderRun", OpencvTextOCRBeamSearchDecoderRun_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::textDetectorDetect", OpencvTextTextDetectorDetect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::textDetectorCNNDetect", OpencvTextTextDetectorCNNDetect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::computeNMChannels", OpencvTextComputeNMChannels_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::erGrouping", OpencvTextErGrouping_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createOCRHMMTransitionsTable", OpencvTextCreateOCRHMMTransitionsTable_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::loadOCRHMMClassifier", OpencvTextLoadOCRHMMClassifier_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::loadOCRHMMClassifierCNN", OpencvTextLoadOCRHMMClassifierCNN_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::loadOCRHMMClassifierNM", OpencvTextLoadOCRHMMClassifierNM_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::loadOCRBeamSearchClassifierCNN", OpencvTextLoadOCRBeamSearchClassifierCNN_Cmd, nullptr, nullptr);
    // TODO: register utility and processing commands (computeNMChannels, erGrouping, etc.)
} 