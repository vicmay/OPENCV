#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/face.hpp>
#include <unordered_map>
#include <string>

using namespace cv;
using namespace cv::face;

// Handle management for recognizers
static std::unordered_map<std::string, Ptr<LBPHFaceRecognizer>> lbph_handles;
static std::unordered_map<std::string, Ptr<BasicFaceRecognizer>> eigen_handles;
static std::unordered_map<std::string, Ptr<BasicFaceRecognizer>> fisher_handles;
static std::unordered_map<std::string, Ptr<Facemark>> facemarklbf_handles;
static int lbph_counter = 0, eigen_counter = 0, fisher_counter = 0, facemarklbf_counter = 0;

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

// TCL: opencv::face::createLBPHFaceRecognizer ?-radius val -neighbors val -grid_x val -grid_y val -threshold val?
TCL_CMD_IMPL(OpencvFaceCreateLBPHFaceRecognizer) {
    std::map<std::string, Tcl_Obj*> args;
    parse_named_args(interp, objc, objv, args);
    int radius = 1, neighbors = 8, grid_x = 8, grid_y = 8;
    double threshold = DBL_MAX;
    if (args.count("-radius")) Tcl_GetIntFromObj(interp, args["-radius"], &radius);
    if (args.count("-neighbors")) Tcl_GetIntFromObj(interp, args["-neighbors"], &neighbors);
    if (args.count("-grid_x")) Tcl_GetIntFromObj(interp, args["-grid_x"], &grid_x);
    if (args.count("-grid_y")) Tcl_GetIntFromObj(interp, args["-grid_y"], &grid_y);
    if (args.count("-threshold")) Tcl_GetDoubleFromObj(interp, args["-threshold"], &threshold);
    auto recognizer = LBPHFaceRecognizer::create(radius, neighbors, grid_x, grid_y, threshold);
    std::string handle = "lbph_" + std::to_string(++lbph_counter);
    lbph_handles[handle] = recognizer;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::face::createEigenFaceRecognizer ?-num_components val -threshold val?
TCL_CMD_IMPL(OpencvFaceCreateEigenFaceRecognizer) {
    std::map<std::string, Tcl_Obj*> args;
    parse_named_args(interp, objc, objv, args);
    int num_components = 0;
    double threshold = DBL_MAX;
    if (args.count("-num_components")) Tcl_GetIntFromObj(interp, args["-num_components"], &num_components);
    if (args.count("-threshold")) Tcl_GetDoubleFromObj(interp, args["-threshold"], &threshold);
    auto recognizer = EigenFaceRecognizer::create(num_components, threshold);
    std::string handle = "eigen_" + std::to_string(++eigen_counter);
    eigen_handles[handle] = recognizer;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::face::createFisherFaceRecognizer ?-num_components val -threshold val?
TCL_CMD_IMPL(OpencvFaceCreateFisherFaceRecognizer) {
    std::map<std::string, Tcl_Obj*> args;
    parse_named_args(interp, objc, objv, args);
    int num_components = 0;
    double threshold = DBL_MAX;
    if (args.count("-num_components")) Tcl_GetIntFromObj(interp, args["-num_components"], &num_components);
    if (args.count("-threshold")) Tcl_GetDoubleFromObj(interp, args["-threshold"], &threshold);
    auto recognizer = FisherFaceRecognizer::create(num_components, threshold);
    std::string handle = "fisher_" + std::to_string(++fisher_counter);
    fisher_handles[handle] = recognizer;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::face::createFacemarkLBF
TCL_CMD_IMPL(OpencvFaceCreateFacemarkLBF) {
    auto facemark = FacemarkLBF::create();
    std::string handle = "facemarklbf_" + std::to_string(++facemarklbf_counter);
    facemarklbf_handles[handle] = facemark;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::face::lbphTrain -handle val -images val -labels val
TCL_CMD_IMPL(OpencvFaceLBPHTrain) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-images") || !args.count("-labels")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -images -labels", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = lbph_handles.find(handle);
    if (it == lbph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid LBPH handle", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_Obj* imagesList = args["-images"];
    Tcl_Obj* labelsList = args["-labels"];
    int imgLen, lblLen;
    Tcl_ListObjLength(interp, imagesList, &imgLen);
    Tcl_ListObjLength(interp, labelsList, &lblLen);
    if (imgLen != lblLen) {
        Tcl_SetResult(interp, (char*)"Images and labels list must be same length", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> images;
    std::vector<int> labels;
    for (int i = 0; i < imgLen; ++i) {
        Tcl_Obj* imgObj;
        Tcl_ListObjIndex(interp, imagesList, i, &imgObj);
        images.push_back(MatWrapper::GetMatFromObj(interp, imgObj));
        Tcl_Obj* lblObj;
        Tcl_ListObjIndex(interp, labelsList, i, &lblObj);
        int lbl;
        Tcl_GetIntFromObj(interp, lblObj, &lbl);
        labels.push_back(lbl);
    }
    it->second->train(images, labels);
    return TCL_OK;
}

// TCL: opencv::face::lbphPredict -handle val -image val
TCL_CMD_IMPL(OpencvFaceLBPHPredict) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = lbph_handles.find(handle);
    if (it == lbph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid LBPH handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    int label = -1;
    double confidence = 0.0;
    it->second->predict(img, label, confidence);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(label));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(confidence));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// TCL: opencv::face::lbphSave -handle val -filename val
TCL_CMD_IMPL(OpencvFaceLBPHSave) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = lbph_handles.find(handle);
    if (it == lbph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid LBPH handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    it->second->save(filename);
    return TCL_OK;
}

// TCL: opencv::face::lbphLoad -handle val -filename val
TCL_CMD_IMPL(OpencvFaceLBPHLoad) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = lbph_handles.find(handle);
    if (it == lbph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid LBPH handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    it->second->read(filename);
    return TCL_OK;
}

// Eigen and Fisher recognizers share BasicFaceRecognizer interface
#define FACE_BASIC_METHODS(NAME, HANDLES, TYPE) \
TCL_CMD_IMPL(OpencvFace##NAME##Train) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle") || !args.count("-images") || !args.count("-labels")) { \
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -images -labels", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    Tcl_Obj* imagesList = args["-images"]; \
    Tcl_Obj* labelsList = args["-labels"]; \
    int imgLen, lblLen; \
    Tcl_ListObjLength(interp, imagesList, &imgLen); \
    Tcl_ListObjLength(interp, labelsList, &lblLen); \
    if (imgLen != lblLen) { \
        Tcl_SetResult(interp, (char*)"Images and labels list must be same length", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::vector<cv::Mat> images; \
    std::vector<int> labels; \
    for (int i = 0; i < imgLen; ++i) { \
        Tcl_Obj* imgObj; Tcl_ListObjIndex(interp, imagesList, i, &imgObj); \
        images.push_back(MatWrapper::GetMatFromObj(interp, imgObj)); \
        Tcl_Obj* lblObj; Tcl_ListObjIndex(interp, labelsList, i, &lblObj); \
        int lbl; Tcl_GetIntFromObj(interp, lblObj, &lbl); \
        labels.push_back(lbl); \
    } \
    it->second->train(images, labels); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##Predict) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle") || !args.count("-image")) { \
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]); \
    int label = -1; double confidence = 0.0; \
    it->second->predict(img, label, confidence); \
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr); \
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(label)); \
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(confidence)); \
    Tcl_SetObjResult(interp, result); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##Save) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle") || !args.count("-filename")) { \
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -filename", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string filename = Tcl_GetString(args["-filename"]); \
    it->second->save(filename); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##Load) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle") || !args.count("-filename")) { \
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -filename", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string filename = Tcl_GetString(args["-filename"]); \
    it->second->read(filename); \
    return TCL_OK; \
}

FACE_BASIC_METHODS(Eigen, eigen_handles, EigenFaceRecognizer)
FACE_BASIC_METHODS(Fisher, fisher_handles, FisherFaceRecognizer)

// Registration
extern "C" DLLEXPORT void RegisterFaceCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::face::createLBPHFaceRecognizer", OpencvFaceCreateLBPHFaceRecognizer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createEigenFaceRecognizer", OpencvFaceCreateEigenFaceRecognizer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createFisherFaceRecognizer", OpencvFaceCreateFisherFaceRecognizer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createFacemarkLBF", OpencvFaceCreateFacemarkLBF_Cmd, nullptr, nullptr);
    // LBPH
    Tcl_CreateObjCommand(interp, "opencv::face::lbphTrain", OpencvFaceLBPHTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphPredict", OpencvFaceLBPHPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphSave", OpencvFaceLBPHSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphLoad", OpencvFaceLBPHLoad_Cmd, nullptr, nullptr);
    // Eigen
    Tcl_CreateObjCommand(interp, "opencv::face::eigenTrain", OpencvFaceEigenTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenPredict", OpencvFaceEigenPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenSave", OpencvFaceEigenSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenLoad", OpencvFaceEigenLoad_Cmd, nullptr, nullptr);
    // Fisher
    Tcl_CreateObjCommand(interp, "opencv::face::fisherTrain", OpencvFaceFisherTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherPredict", OpencvFaceFisherPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherSave", OpencvFaceFisherSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherLoad", OpencvFaceFisherLoad_Cmd, nullptr, nullptr);
} 