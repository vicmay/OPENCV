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

// TCL: opencv::text::createERFilterNM1
TCL_CMD_IMPL(OpencvTextCreateERFilterNM1) {
    // TODO: implement full argument parsing and creation
    auto er = createERFilterNM1("", 1, 0.00025f, 0.13f, 0.4f, true, 0.1f);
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
// TCL: opencv::text::createOCRHMMDecoder
TCL_CMD_IMPL(OpencvTextCreateOCRHMMDecoder) {
    // TODO: implement full argument parsing and creation
    auto ocr = OCRHMMDecoder::create(nullptr, "", "");
    std::string handle = "ocrhmm_" + std::to_string(++ocrhmm_counter);
    ocrhmm_handles[handle] = ocr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::text::createOCRBeamSearchDecoder
TCL_CMD_IMPL(OpencvTextCreateOCRBeamSearchDecoder) {
    // TODO: implement full argument parsing and creation
    auto ocr = OCRBeamSearchDecoder::create(nullptr, "", "", std::vector<std::string>(), cv::Mat());
    std::string handle = "ocrbeam_" + std::to_string(++ocrbeam_counter);
    ocrbeam_handles[handle] = ocr;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::text::createTextDetector
TCL_CMD_IMPL(OpencvTextCreateTextDetector) {
    // TODO: implement full argument parsing and creation
    auto det = TextDetector::create("", "");
    std::string handle = "textdet_" + std::to_string(++textdetector_counter);
    textdetector_handles[handle] = det;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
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

// Registration function for text commands
extern "C" DLLEXPORT void RegisterTextCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::text::createERFilterNM1", OpencvTextCreateERFilterNM1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createOCRTesseract", OpencvTextCreateOCRTesseract_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createOCRHMMDecoder", OpencvTextCreateOCRHMMDecoder_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createOCRBeamSearchDecoder", OpencvTextCreateOCRBeamSearchDecoder_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createTextDetector", OpencvTextCreateTextDetector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::text::createTextDetectorCNN", OpencvTextCreateTextDetectorCNN_Cmd, nullptr, nullptr);
    // TODO: register utility and processing commands (computeNMChannels, erGrouping, etc.)
} 