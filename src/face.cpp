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

// Handle management for advanced facemark and MACE
static std::unordered_map<std::string, Ptr<Facemark>> facemarkaam_handles;
static std::unordered_map<std::string, Ptr<Facemark>> facemarkkazemi_handles;
static std::unordered_map<std::string, Ptr<MACE>> mace_handles;
static int facemarkaam_counter = 0, facemarkkazemi_counter = 0, mace_counter = 0;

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

// TCL: opencv::face::createFacemarkAAM
TCL_CMD_IMPL(OpencvFaceCreateFacemarkAAM) {
    auto facemark = FacemarkAAM::create();
    std::string handle = "facemarkaam_" + std::to_string(++facemarkaam_counter);
    facemarkaam_handles[handle] = facemark;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::face::createFacemarkKazemi
TCL_CMD_IMPL(OpencvFaceCreateFacemarkKazemi) {
    auto facemark = FacemarkKazemi::create();
    std::string handle = "facemarkkazemi_" + std::to_string(++facemarkkazemi_counter);
    facemarkkazemi_handles[handle] = facemark;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// TCL: opencv::face::createMACE
TCL_CMD_IMPL(OpencvFaceCreateMACE) {
    auto mace = MACE::create();
    std::string handle = "mace_" + std::to_string(++mace_counter);
    mace_handles[handle] = mace;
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

// TCL: opencv::face::facemarkLBFLoadModel -handle val -model val
TCL_CMD_IMPL(OpencvFaceFacemarkLBFLoadModel) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-model")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -model", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = facemarklbf_handles.find(handle);
    if (it == facemarklbf_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FacemarkLBF handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string model = Tcl_GetString(args["-model"]);
    it->second->loadModel(model);
    return TCL_OK;
}

// TCL: opencv::face::facemarkLBFFit -handle val -image val -faces val
TCL_CMD_IMPL(OpencvFaceFacemarkLBFFit) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image") || !args.count("-faces")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image -faces", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = facemarklbf_handles.find(handle);
    if (it == facemarklbf_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FacemarkLBF handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    Tcl_Obj* facesList = args["-faces"];
    int facesLen;
    Tcl_ListObjLength(interp, facesList, &facesLen);
    std::vector<cv::Rect> faces;
    for (int i = 0; i < facesLen; ++i) {
        Tcl_Obj* rectObj;
        Tcl_ListObjIndex(interp, facesList, i, &rectObj);
        int rectLen;
        Tcl_ListObjLength(interp, rectObj, &rectLen);
        if (rectLen != 4) {
            Tcl_SetResult(interp, (char*)"Each face rect must have 4 elements (x y w h)", TCL_STATIC);
            return TCL_ERROR;
        }
        int x, y, w, h;
        Tcl_Obj* valObj;
        Tcl_ListObjIndex(interp, rectObj, 0, &valObj); Tcl_GetIntFromObj(interp, valObj, &x);
        Tcl_ListObjIndex(interp, rectObj, 1, &valObj); Tcl_GetIntFromObj(interp, valObj, &y);
        Tcl_ListObjIndex(interp, rectObj, 2, &valObj); Tcl_GetIntFromObj(interp, valObj, &w);
        Tcl_ListObjIndex(interp, rectObj, 3, &valObj); Tcl_GetIntFromObj(interp, valObj, &h);
        faces.emplace_back(x, y, w, h);
    }
    std::vector<std::vector<cv::Point2f>> landmarks;
    bool ok = it->second->fit(img, faces, landmarks);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& lm : landmarks) {
        Tcl_Obj* lmList = Tcl_NewListObj(0, nullptr);
        for (const auto& pt : lm) {
            Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
            Tcl_ListObjAppendElement(interp, lmList, ptList);
        }
        Tcl_ListObjAppendElement(interp, result, lmList);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}

// TCL: opencv::face::drawFacemarks -image val -points val ?-color {b g r}?
TCL_CMD_IMPL(OpencvFaceDrawFacemarks) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-points")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -image -points", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    Tcl_Obj* pointsList = args["-points"];
    int ptsLen;
    Tcl_ListObjLength(interp, pointsList, &ptsLen);
    std::vector<cv::Point2f> points;
    for (int i = 0; i < ptsLen; ++i) {
        Tcl_Obj* ptObj;
        Tcl_ListObjIndex(interp, pointsList, i, &ptObj);
        int ptLen;
        Tcl_ListObjLength(interp, ptObj, &ptLen);
        if (ptLen != 2) {
            Tcl_SetResult(interp, (char*)"Each point must have 2 elements (x y)", TCL_STATIC);
            return TCL_ERROR;
        }
        double x, y;
        Tcl_Obj* valObj;
        Tcl_ListObjIndex(interp, ptObj, 0, &valObj); Tcl_GetDoubleFromObj(interp, valObj, &x);
        Tcl_ListObjIndex(interp, ptObj, 1, &valObj); Tcl_GetDoubleFromObj(interp, valObj, &y);
        points.emplace_back(x, y);
    }
    cv::Scalar color(255, 0, 0);
    if (args.count("-color")) {
        Tcl_Obj* colorList = args["-color"];
        int colorLen;
        Tcl_ListObjLength(interp, colorList, &colorLen);
        if (colorLen == 3) {
            int b, g, r;
            Tcl_Obj* valObj;
            Tcl_ListObjIndex(interp, colorList, 0, &valObj); Tcl_GetIntFromObj(interp, valObj, &b);
            Tcl_ListObjIndex(interp, colorList, 1, &valObj); Tcl_GetIntFromObj(interp, valObj, &g);
            Tcl_ListObjIndex(interp, colorList, 2, &valObj); Tcl_GetIntFromObj(interp, valObj, &r);
            color = cv::Scalar(b, g, r);
        }
    }
    cv::face::drawFacemarks(img, points, color);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, img));
    return TCL_OK;
}

// TCL: opencv::face::getFacesHAAR -image val -cascade val
TCL_CMD_IMPL(OpencvFaceGetFacesHAAR) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-cascade")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -image -cascade", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::string cascade = Tcl_GetString(args["-cascade"]);
    std::vector<cv::Rect> faces;
    bool ok = cv::face::getFacesHAAR(img, faces, cascade);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& r : faces) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.height));
        Tcl_ListObjAppendElement(interp, result, rectList);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}

// FacemarkAAM: loadModel, fit
TCL_CMD_IMPL(OpencvFaceFacemarkAAMLoadModel) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-model")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -model", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = facemarkaam_handles.find(handle);
    if (it == facemarkaam_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FacemarkAAM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string model = Tcl_GetString(args["-model"]);
    it->second->loadModel(model);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceFacemarkAAMFit) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image") || !args.count("-faces")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image -faces", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = facemarkaam_handles.find(handle);
    if (it == facemarkaam_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FacemarkAAM handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    Tcl_Obj* facesList = args["-faces"];
    int facesLen;
    Tcl_ListObjLength(interp, facesList, &facesLen);
    std::vector<cv::Rect> faces;
    for (int i = 0; i < facesLen; ++i) {
        Tcl_Obj* rectObj;
        Tcl_ListObjIndex(interp, facesList, i, &rectObj);
        int rectLen;
        Tcl_ListObjLength(interp, rectObj, &rectLen);
        if (rectLen != 4) {
            Tcl_SetResult(interp, (char*)"Each face rect must have 4 elements (x y w h)", TCL_STATIC);
            return TCL_ERROR;
        }
        int x, y, w, h;
        Tcl_Obj* valObj;
        Tcl_ListObjIndex(interp, rectObj, 0, &valObj); Tcl_GetIntFromObj(interp, valObj, &x);
        Tcl_ListObjIndex(interp, rectObj, 1, &valObj); Tcl_GetIntFromObj(interp, valObj, &y);
        Tcl_ListObjIndex(interp, rectObj, 2, &valObj); Tcl_GetIntFromObj(interp, valObj, &w);
        Tcl_ListObjIndex(interp, rectObj, 3, &valObj); Tcl_GetIntFromObj(interp, valObj, &h);
        faces.emplace_back(x, y, w, h);
    }
    std::vector<std::vector<cv::Point2f>> landmarks;
    bool ok = it->second->fit(img, faces, landmarks);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& lm : landmarks) {
        Tcl_Obj* lmList = Tcl_NewListObj(0, nullptr);
        for (const auto& pt : lm) {
            Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
            Tcl_ListObjAppendElement(interp, lmList, ptList);
        }
        Tcl_ListObjAppendElement(interp, result, lmList);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}
// FacemarkKazemi: loadModel, fit
TCL_CMD_IMPL(OpencvFaceFacemarkKazemiLoadModel) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-model")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -model", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = facemarkkazemi_handles.find(handle);
    if (it == facemarkkazemi_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FacemarkKazemi handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string model = Tcl_GetString(args["-model"]);
    it->second->loadModel(model);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceFacemarkKazemiFit) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image") || !args.count("-faces")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image -faces", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = facemarkkazemi_handles.find(handle);
    if (it == facemarkkazemi_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid FacemarkKazemi handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    Tcl_Obj* facesList = args["-faces"];
    int facesLen;
    Tcl_ListObjLength(interp, facesList, &facesLen);
    std::vector<cv::Rect> faces;
    for (int i = 0; i < facesLen; ++i) {
        Tcl_Obj* rectObj;
        Tcl_ListObjIndex(interp, facesList, i, &rectObj);
        int rectLen;
        Tcl_ListObjLength(interp, rectObj, &rectLen);
        if (rectLen != 4) {
            Tcl_SetResult(interp, (char*)"Each face rect must have 4 elements (x y w h)", TCL_STATIC);
            return TCL_ERROR;
        }
        int x, y, w, h;
        Tcl_Obj* valObj;
        Tcl_ListObjIndex(interp, rectObj, 0, &valObj); Tcl_GetIntFromObj(interp, valObj, &x);
        Tcl_ListObjIndex(interp, rectObj, 1, &valObj); Tcl_GetIntFromObj(interp, valObj, &y);
        Tcl_ListObjIndex(interp, rectObj, 2, &valObj); Tcl_GetIntFromObj(interp, valObj, &w);
        Tcl_ListObjIndex(interp, rectObj, 3, &valObj); Tcl_GetIntFromObj(interp, valObj, &h);
        faces.emplace_back(x, y, w, h);
    }
    std::vector<std::vector<cv::Point2f>> landmarks;
    bool ok = it->second->fit(img, faces, landmarks);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& lm : landmarks) {
        Tcl_Obj* lmList = Tcl_NewListObj(0, nullptr);
        for (const auto& pt : lm) {
            Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
            Tcl_ListObjAppendElement(interp, lmList, ptList);
        }
        Tcl_ListObjAppendElement(interp, result, lmList);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}
// MACE: train, same (no authenticate in OpenCV 4.6.0)
TCL_CMD_IMPL(OpencvFaceMACETrain) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-images")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -images", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = mace_handles.find(handle);
    if (it == mace_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MACE handle", TCL_STATIC);
        return TCL_ERROR;
    }
    Tcl_Obj* imagesList = args["-images"];
    int imgLen;
    Tcl_ListObjLength(interp, imagesList, &imgLen);
    std::vector<cv::Mat> images;
    for (int i = 0; i < imgLen; ++i) {
        Tcl_Obj* imgObj;
        Tcl_ListObjIndex(interp, imagesList, i, &imgObj);
        images.push_back(MatWrapper::GetMatFromObj(interp, imgObj));
    }
    it->second->train(images);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceMACEAuthenticate) {
    // OpenCV 4.6.0 MACE does not have authenticate; use same if available, else stub
    Tcl_SetResult(interp, (char*)"MACE::authenticate not available in OpenCV 4.6.0; use MACE::same or correlate if needed", TCL_STATIC);
    return TCL_ERROR;
}
// Utility: loadDatasetList
TCL_CMD_IMPL(OpencvFaceLoadDatasetList) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-imageList") || !args.count("-annotationList")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -imageList -annotationList", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string imageList = Tcl_GetString(args["-imageList"]);
    std::string annotationList = Tcl_GetString(args["-annotationList"]);
    std::vector<std::string> images, annotations;
    bool ok = cv::face::loadDatasetList(imageList, annotationList, images, annotations);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (size_t i = 0; i < images.size(); ++i) {
        Tcl_Obj* pair = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, pair, Tcl_NewStringObj(images[i].c_str(), -1));
        Tcl_ListObjAppendElement(interp, pair, Tcl_NewStringObj(annotations[i].c_str(), -1));
        Tcl_ListObjAppendElement(interp, result, pair);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}
// Utility: loadFacePoints
TCL_CMD_IMPL(OpencvFaceLoadFacePoints) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    std::vector<cv::Point2f> points;
    bool ok = cv::face::loadFacePoints(filename, points);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& pt : points) {
        Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
        Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
        Tcl_ListObjAppendElement(interp, result, ptList);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}
// Utility: loadTrainingData
TCL_CMD_IMPL(OpencvFaceLoadTrainingData) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-filename")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -filename", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string filename = Tcl_GetString(args["-filename"]);
    std::vector<std::string> images;
    std::vector<std::vector<cv::Point2f>> facePoints;
    bool ok = cv::face::loadTrainingData(filename, images, facePoints);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (size_t i = 0; i < images.size(); ++i) {
        Tcl_Obj* pair = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, pair, Tcl_NewStringObj(images[i].c_str(), -1));
        Tcl_Obj* ptsList = Tcl_NewListObj(0, nullptr);
        for (const auto& pt : facePoints[i]) {
            Tcl_Obj* ptList = Tcl_NewListObj(0, nullptr);
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.x));
            Tcl_ListObjAppendElement(interp, ptList, Tcl_NewDoubleObj(pt.y));
            Tcl_ListObjAppendElement(interp, ptsList, ptList);
        }
        Tcl_ListObjAppendElement(interp, pair, ptsList);
        Tcl_ListObjAppendElement(interp, result, pair);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}
// Utility: getFaces (generic)
TCL_CMD_IMPL(OpencvFaceGetFaces) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -image", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::vector<cv::Rect> faces;
    bool ok = cv::face::getFaces(img, faces, nullptr);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& r : faces) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.height));
        Tcl_ListObjAppendElement(interp, result, rectList);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}
// Facemark: setFaceDetector (stub, not implemented)
TCL_CMD_IMPL(OpencvFaceFacemarkSetFaceDetector) {
    Tcl_SetResult(interp, (char*)"setFaceDetector not implemented in TCL binding", TCL_STATIC);
    return TCL_ERROR;
}
// Facemark: training (stub, not implemented)
TCL_CMD_IMPL(OpencvFaceFacemarkTraining) {
    Tcl_SetResult(interp, (char*)"Facemark training not implemented in TCL binding", TCL_STATIC);
    return TCL_ERROR;
}

// FacemarkTrain/Facemark methods
TCL_CMD_IMPL(OpencvFaceFacemarkAddTrainingSample) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image") || !args.count("-landmarks")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -image -landmarks", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = facemarklbf_handles.find(handle);
    if (it == facemarklbf_handles.end()) it = facemarkaam_handles.find(handle);
    if (it == facemarkaam_handles.end()) it = facemarkkazemi_handles.find(handle);
    if (it == facemarkkazemi_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid Facemark handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    Tcl_Obj* lmList = args["-landmarks"];
    int ptsLen;
    Tcl_ListObjLength(interp, lmList, &ptsLen);
    std::vector<cv::Point2f> landmarks;
    for (int i = 0; i < ptsLen; ++i) {
        Tcl_Obj* ptObj;
        Tcl_ListObjIndex(interp, lmList, i, &ptObj);
        int ptLen;
        Tcl_ListObjLength(interp, ptObj, &ptLen);
        if (ptLen != 2) {
            Tcl_SetResult(interp, (char*)"Each point must have 2 elements (x y)", TCL_STATIC);
            return TCL_ERROR;
        }
        double x, y;
        Tcl_Obj* valObj;
        Tcl_ListObjIndex(interp, ptObj, 0, &valObj); Tcl_GetDoubleFromObj(interp, valObj, &x);
        Tcl_ListObjIndex(interp, ptObj, 1, &valObj); Tcl_GetDoubleFromObj(interp, valObj, &y);
        landmarks.emplace_back(x, y);
    }
    bool ok = std::dynamic_pointer_cast<FacemarkTrain>(it->second)->addTrainingSample(img, landmarks);
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(ok));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceFacemarkGetData) {
    // FacemarkTrain/Facemark getData (not available in OpenCV 4.6.0)
    Tcl_SetResult(interp, (char*)"FacemarkTrain::getData not available in OpenCV 4.6.0", TCL_STATIC);
    return TCL_ERROR;
}
TCL_CMD_IMPL(OpencvFaceFacemarkGetFaces) {
    // Facemark getFaces (not available in OpenCV 4.6.0)
    Tcl_SetResult(interp, (char*)"Facemark::getFaces not available in OpenCV 4.6.0; use utility getFaces instead", TCL_STATIC);
    return TCL_ERROR;
}

// Advanced recognizer methods: setLabelInfo, getLabelInfo, getLabelsByString, update
#define FACE_LABEL_METHODS(NAME, HANDLES) \
TCL_CMD_IMPL(OpencvFace##NAME##SetLabelInfo) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle") || !args.count("-label") || !args.count("-info")) { \
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -label -info", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    int label; \
    Tcl_GetIntFromObj(interp, args["-label"], &label); \
    std::string info = Tcl_GetString(args["-info"]); \
    it->second->setLabelInfo(label, info); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##GetLabelInfo) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle") || !args.count("-label")) { \
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -label", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    int label; \
    Tcl_GetIntFromObj(interp, args["-label"], &label); \
    std::string info = it->second->getLabelInfo(label); \
    Tcl_SetObjResult(interp, Tcl_NewStringObj(info.c_str(), -1)); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##GetLabelsByString) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle") || !args.count("-str")) { \
        Tcl_SetResult(interp, (char*)"Missing required arguments: -handle -str", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string str = Tcl_GetString(args["-str"]); \
    std::vector<int> labels = it->second->getLabelsByString(str); \
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr); \
    for (int lbl : labels) Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(lbl)); \
    Tcl_SetObjResult(interp, result); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##Update) { \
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
    it->second->update(images, labels); \
    return TCL_OK; \
}

FACE_LABEL_METHODS(LBPH, lbph_handles)
FACE_LABEL_METHODS(Eigen, eigen_handles)
FACE_LABEL_METHODS(Fisher, fisher_handles)

// LBPHFaceRecognizer getters
TCL_CMD_IMPL(OpencvFaceLBPHGetHistograms) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = lbph_handles.find(handle);
    if (it == lbph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid LBPH handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> hists = it->second->getHistograms();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& h : hists) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, h));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceLBPHGetLabels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = lbph_handles.find(handle);
    if (it == lbph_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid LBPH handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<int> labels = it->second->getLabels();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (int lbl : labels) Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(lbl));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Eigen/Fisher getters
#define FACE_EIGEN_GETTERS(NAME, HANDLES) \
TCL_CMD_IMPL(OpencvFace##NAME##GetEigenValues) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle")) { \
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    cv::Mat vals = it->second->getEigenValues(); \
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, vals)); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##GetEigenVectors) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle")) { \
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    cv::Mat vecs = it->second->getEigenVectors(); \
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, vecs)); \
    return TCL_OK; \
} \
TCL_CMD_IMPL(OpencvFace##NAME##GetProjections) { \
    std::map<std::string, Tcl_Obj*> args; \
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR; \
    if (!args.count("-handle")) { \
        Tcl_SetResult(interp, (char*)"Missing required argument: -handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::string handle = Tcl_GetString(args["-handle"]); \
    auto it = HANDLES.find(handle); \
    if (it == HANDLES.end()) { \
        Tcl_SetResult(interp, (char*)"Invalid " #NAME " handle", TCL_STATIC); \
        return TCL_ERROR; \
    } \
    std::vector<cv::Mat> projs = it->second->getProjections(); \
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr); \
    for (const auto& p : projs) Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, p)); \
    Tcl_SetObjResult(interp, result); \
    return TCL_OK; \
}
FACE_EIGEN_GETTERS(Eigen, eigen_handles)
FACE_EIGEN_GETTERS(Fisher, fisher_handles)

// CParams construction for getFaces
TCL_CMD_IMPL(OpencvFaceCreateCParams) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cascade")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cascade", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string cascade = Tcl_GetString(args["-cascade"]);
    // Optionally add more params as needed
    CParams* params = new CParams(cascade);
    Tcl_SetObjResult(interp, Tcl_NewWideIntObj(reinterpret_cast<Tcl_WideInt>(params)));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceDeleteCParams) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cparams_ptr");
        return TCL_ERROR;
    }
    Tcl_WideInt ptr;
    if (Tcl_GetWideIntFromObj(interp, objv[1], &ptr) != TCL_OK) return TCL_ERROR;
    delete reinterpret_cast<CParams*>(ptr);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceGetFacesWithParams) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image") || !args.count("-cparams")) {
        Tcl_SetResult(interp, (char*)"Missing required arguments: -image -cparams", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    Tcl_WideInt ptr;
    if (Tcl_GetWideIntFromObj(interp, args["-cparams"], &ptr) != TCL_OK) return TCL_ERROR;
    CParams* params = reinterpret_cast<CParams*>(ptr);
    std::vector<cv::Rect> faces;
    bool ok = cv::face::getFaces(img, faces, params);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& r : faces) {
        Tcl_Obj* rectList = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.x));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.y));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.width));
        Tcl_ListObjAppendElement(interp, rectList, Tcl_NewIntObj(r.height));
        Tcl_ListObjAppendElement(interp, result, rectList);
    }
    Tcl_SetObjResult(interp, result);
    return ok ? TCL_OK : TCL_ERROR;
}
// PredictCollector/StandardCollector (stub, as full callback support is not practical in TCL)
TCL_CMD_IMPL(OpencvFaceCreateStandardCollector) {
    // In C++: Ptr<PredictCollector> collector = StandardCollector::create(threshold);
    // In TCL, just return a dummy pointer for now
    double threshold = DBL_MAX;
    if (objc == 2) Tcl_GetDoubleFromObj(interp, objv[1], &threshold);
    void* dummy = reinterpret_cast<void*>(static_cast<size_t>(threshold));
    Tcl_SetObjResult(interp, Tcl_NewWideIntObj(reinterpret_cast<Tcl_WideInt>(dummy)));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvFaceDeleteStandardCollector) {
    // No-op for dummy
    return TCL_OK;
}

// Registration
extern "C" DLLEXPORT void RegisterFaceCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::face::createLBPHFaceRecognizer", OpencvFaceCreateLBPHFaceRecognizer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createEigenFaceRecognizer", OpencvFaceCreateEigenFaceRecognizer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createFisherFaceRecognizer", OpencvFaceCreateFisherFaceRecognizer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createFacemarkLBF", OpencvFaceCreateFacemarkLBF_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createFacemarkAAM", OpencvFaceCreateFacemarkAAM_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createFacemarkKazemi", OpencvFaceCreateFacemarkKazemi_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createMACE", OpencvFaceCreateMACE_Cmd, nullptr, nullptr);
    // LBPH
    Tcl_CreateObjCommand(interp, "opencv::face::lbphTrain", OpencvFaceLBPHTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphPredict", OpencvFaceLBPHPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphSave", OpencvFaceLBPHSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphLoad", OpencvFaceLBPHLoad_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphSetLabelInfo", OpencvFaceLBPHSetLabelInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphGetLabelInfo", OpencvFaceLBPHGetLabelInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphGetLabelsByString", OpencvFaceLBPHGetLabelsByString_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphUpdate", OpencvFaceLBPHUpdate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphGetHistograms", OpencvFaceLBPHGetHistograms_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::lbphGetLabels", OpencvFaceLBPHGetLabels_Cmd, nullptr, nullptr);
    // Eigen
    Tcl_CreateObjCommand(interp, "opencv::face::eigenTrain", OpencvFaceEigenTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenPredict", OpencvFaceEigenPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenSave", OpencvFaceEigenSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenLoad", OpencvFaceEigenLoad_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenSetLabelInfo", OpencvFaceEigenSetLabelInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenGetLabelInfo", OpencvFaceEigenGetLabelInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenGetLabelsByString", OpencvFaceEigenGetLabelsByString_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenUpdate", OpencvFaceEigenUpdate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenGetEigenValues", OpencvFaceEigenGetEigenValues_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenGetEigenVectors", OpencvFaceEigenGetEigenVectors_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::eigenGetProjections", OpencvFaceEigenGetProjections_Cmd, nullptr, nullptr);
    // Fisher
    Tcl_CreateObjCommand(interp, "opencv::face::fisherTrain", OpencvFaceFisherTrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherPredict", OpencvFaceFisherPredict_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherSave", OpencvFaceFisherSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherLoad", OpencvFaceFisherLoad_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherSetLabelInfo", OpencvFaceFisherSetLabelInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherGetLabelInfo", OpencvFaceFisherGetLabelInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherGetLabelsByString", OpencvFaceFisherGetLabelsByString_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherUpdate", OpencvFaceFisherUpdate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherGetEigenValues", OpencvFaceFisherGetEigenValues_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherGetEigenVectors", OpencvFaceFisherGetEigenVectors_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::fisherGetProjections", OpencvFaceFisherGetProjections_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkLBFLoadModel", OpencvFaceFacemarkLBFLoadModel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkLBFFit", OpencvFaceFacemarkLBFFit_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::drawFacemarks", OpencvFaceDrawFacemarks_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::getFacesHAAR", OpencvFaceGetFacesHAAR_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkAAMLoadModel", OpencvFaceFacemarkAAMLoadModel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkAAMFit", OpencvFaceFacemarkAAMFit_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkKazemiLoadModel", OpencvFaceFacemarkKazemiLoadModel_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkKazemiFit", OpencvFaceFacemarkKazemiFit_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::maceTrain", OpencvFaceMACETrain_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::maceAuthenticate", OpencvFaceMACEAuthenticate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::loadDatasetList", OpencvFaceLoadDatasetList_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::loadFacePoints", OpencvFaceLoadFacePoints_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::loadTrainingData", OpencvFaceLoadTrainingData_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::getFaces", OpencvFaceGetFaces_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkSetFaceDetector", OpencvFaceFacemarkSetFaceDetector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkTraining", OpencvFaceFacemarkTraining_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkAddTrainingSample", OpencvFaceFacemarkAddTrainingSample_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkGetData", OpencvFaceFacemarkGetData_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::facemarkGetFaces", OpencvFaceFacemarkGetFaces_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createCParams", OpencvFaceCreateCParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::deleteCParams", OpencvFaceDeleteCParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::getFacesWithParams", OpencvFaceGetFacesWithParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::createStandardCollector", OpencvFaceCreateStandardCollector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::face::deleteStandardCollector", OpencvFaceDeleteStandardCollector_Cmd, nullptr, nullptr);
} 