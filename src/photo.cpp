#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/photo.hpp>
#include <vector>
#include <string>
#include <map> // Added for named argument parsing

// fastNlMeansDenoising
TCL_CMD_IMPL(OpencvFastNlMeansDenoising) {
    if (objc < 3 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src h ?templateWindowSize? ?searchWindowSize?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty() || src.channels() != 1) {
        Tcl_SetResult(interp, (char*)"Invalid source matrix (must be single-channel)", TCL_STATIC);
        return TCL_ERROR;
    }
    double h_tmp; if (Tcl_GetDoubleFromObj(interp, objv[2], &h_tmp) != TCL_OK) return TCL_ERROR;
    float h = static_cast<float>(h_tmp);
    int templateWindowSize = 7, searchWindowSize = 21;
    if (objc > 3) Tcl_GetIntFromObj(interp, objv[3], &templateWindowSize);
    if (objc > 4) Tcl_GetIntFromObj(interp, objv[4], &searchWindowSize);
    cv::Mat dst;
    cv::fastNlMeansDenoising(src, dst, h, templateWindowSize, searchWindowSize);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// fastNlMeansDenoisingColored
TCL_CMD_IMPL(OpencvFastNlMeansDenoisingColored) {
    if (objc < 3 || objc > 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "src h hColor ?templateWindowSize? ?searchWindowSize?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    if (src.empty() || src.channels() != 3) {
        Tcl_SetResult(interp, (char*)"Invalid source matrix (must be 3-channel)", TCL_STATIC);
        return TCL_ERROR;
    }
    double h_tmp, hColor_tmp;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &h_tmp) != TCL_OK) return TCL_ERROR;
    float h = static_cast<float>(h_tmp);
    if (Tcl_GetDoubleFromObj(interp, objv[3], &hColor_tmp) != TCL_OK) return TCL_ERROR;
    float hColor = static_cast<float>(hColor_tmp);
    int templateWindowSize = 7, searchWindowSize = 21;
    if (objc > 4) Tcl_GetIntFromObj(interp, objv[4], &templateWindowSize);
    if (objc > 5) Tcl_GetIntFromObj(interp, objv[5], &searchWindowSize);
    cv::Mat dst;
    cv::fastNlMeansDenoisingColored(src, dst, h, hColor, templateWindowSize, searchWindowSize);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// fastNlMeansDenoisingMulti
TCL_CMD_IMPL(OpencvFastNlMeansDenoisingMulti) {
    if (objc < 5 || objc > 8) {
        Tcl_WrongNumArgs(interp, 1, objv, "srcImgs imgToDenoiseIndex temporalWindowSize h ?templateWindowSize? ?searchWindowSize?");
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"srcImgs must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> srcImgs;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in srcImgs", TCL_STATIC);
            return TCL_ERROR;
        }
        srcImgs.push_back(img);
    }
    int imgToDenoiseIndex, temporalWindowSize;
    double h_tmp;
    if (Tcl_GetIntFromObj(interp, objv[2], &imgToDenoiseIndex) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &temporalWindowSize) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[4], &h_tmp) != TCL_OK) return TCL_ERROR;
    float h = static_cast<float>(h_tmp);
    int templateWindowSize = 7, searchWindowSize = 21;
    if (objc > 5) Tcl_GetIntFromObj(interp, objv[5], &templateWindowSize);
    if (objc > 6) Tcl_GetIntFromObj(interp, objv[6], &searchWindowSize);
    cv::Mat dst;
    cv::fastNlMeansDenoisingMulti(srcImgs, dst, imgToDenoiseIndex, temporalWindowSize, h, templateWindowSize, searchWindowSize);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// fastNlMeansDenoisingColoredMulti
TCL_CMD_IMPL(OpencvFastNlMeansDenoisingColoredMulti) {
    if (objc < 6 || objc > 9) {
        Tcl_WrongNumArgs(interp, 1, objv, "srcImgs imgToDenoiseIndex temporalWindowSize h hColor ?templateWindowSize? ?searchWindowSize?");
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"srcImgs must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> srcImgs;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in srcImgs", TCL_STATIC);
            return TCL_ERROR;
        }
        srcImgs.push_back(img);
    }
    int imgToDenoiseIndex, temporalWindowSize;
    double h_tmp, hColor_tmp;
    if (Tcl_GetIntFromObj(interp, objv[2], &imgToDenoiseIndex) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &temporalWindowSize) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[4], &h_tmp) != TCL_OK) return TCL_ERROR;
    float h = static_cast<float>(h_tmp);
    if (Tcl_GetDoubleFromObj(interp, objv[5], &hColor_tmp) != TCL_OK) return TCL_ERROR;
    float hColor = static_cast<float>(hColor_tmp);
    int templateWindowSize = 7, searchWindowSize = 21;
    if (objc > 6) Tcl_GetIntFromObj(interp, objv[6], &templateWindowSize);
    if (objc > 7) Tcl_GetIntFromObj(interp, objv[7], &searchWindowSize);
    cv::Mat dst;
    cv::fastNlMeansDenoisingColoredMulti(srcImgs, dst, imgToDenoiseIndex, temporalWindowSize, h, hColor, templateWindowSize, searchWindowSize);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// denoise_TVL1
TCL_CMD_IMPL(OpencvDenoiseTVL1) {
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "srcImgs ?lambda? ?niters?");
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"srcImgs must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> srcImgs;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in srcImgs", TCL_STATIC);
            return TCL_ERROR;
        }
        srcImgs.push_back(img);
    }
    double lambda = 1.0;
    int niters = 30;
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &lambda);
    if (objc > 3) Tcl_GetIntFromObj(interp, objv[3], &niters);
    cv::Mat dst;
    cv::denoise_TVL1(srcImgs, dst, lambda, niters);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// inpaint
TCL_CMD_IMPL(OpencvInpaint) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src inpaintMask inpaintRadius flags");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat mask = MatWrapper::GetMatFromObj(interp, objv[2]);
    double inpaintRadius;
    int flags;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &inpaintRadius) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &flags) != TCL_OK) return TCL_ERROR;
    cv::Mat dst;
    cv::inpaint(src, mask, dst, inpaintRadius, flags);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// seamlessClone
TCL_CMD_IMPL(OpencvSeamlessClone) {
    if (objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "src dst mask center flags");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat dst = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat mask = MatWrapper::GetMatFromObj(interp, objv[3]);
    cv::Point center = OpenCVUtils::GetPointFromList(interp, objv[4]);
    int flags;
    if (Tcl_GetIntFromObj(interp, objv[5], &flags) != TCL_OK) return TCL_ERROR;
    cv::Mat blend;
    cv::seamlessClone(src, dst, mask, center, blend, flags);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, blend));
    return TCL_OK;
}

// colorChange
TCL_CMD_IMPL(OpencvColorChange) {
    if (objc < 4 || objc > 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "src mask ?red_mul? ?green_mul? ?blue_mul?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat mask = MatWrapper::GetMatFromObj(interp, objv[2]);
    double red_mul_tmp = 1.0, green_mul_tmp = 1.0, blue_mul_tmp = 1.0;
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &red_mul_tmp);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &green_mul_tmp);
    if (objc > 5) Tcl_GetDoubleFromObj(interp, objv[5], &blue_mul_tmp);
    float red_mul = static_cast<float>(red_mul_tmp);
    float green_mul = static_cast<float>(green_mul_tmp);
    float blue_mul = static_cast<float>(blue_mul_tmp);
    cv::Mat dst;
    cv::colorChange(src, mask, dst, red_mul, green_mul, blue_mul);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// illuminationChange
TCL_CMD_IMPL(OpencvIlluminationChange) {
    if (objc < 4 || objc > 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "src mask ?alpha? ?beta?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat mask = MatWrapper::GetMatFromObj(interp, objv[2]);
    double alpha_tmp = 0.2, beta_tmp = 0.4;
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &alpha_tmp);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &beta_tmp);
    float alpha = static_cast<float>(alpha_tmp);
    float beta = static_cast<float>(beta_tmp);
    cv::Mat dst;
    cv::illuminationChange(src, mask, dst, alpha, beta);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// textureFlattening
TCL_CMD_IMPL(OpencvTextureFlattening) {
    if (objc < 4 || objc > 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "src mask ?low_threshold? ?high_threshold?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat mask = MatWrapper::GetMatFromObj(interp, objv[2]);
    double low_threshold_tmp = 30, high_threshold_tmp = 45;
    int kernel_size = 3;
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &low_threshold_tmp);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &high_threshold_tmp);
    float low_threshold = static_cast<float>(low_threshold_tmp);
    float high_threshold = static_cast<float>(high_threshold_tmp);
    cv::Mat dst;
    cv::textureFlattening(src, mask, dst, low_threshold, high_threshold, kernel_size);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// pencilSketch
TCL_CMD_IMPL(OpencvPencilSketch) {
    if (objc < 2 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src ?sigma_s? ?sigma_r? ?shade_factor?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    double sigma_s_tmp = 60, sigma_r_tmp = 0.07, shade_factor_tmp = 0.02;
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &sigma_s_tmp);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_r_tmp);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &shade_factor_tmp);
    float sigma_s = static_cast<float>(sigma_s_tmp);
    float sigma_r = static_cast<float>(sigma_r_tmp);
    float shade_factor = static_cast<float>(shade_factor_tmp);
    cv::Mat dst1, dst2;
    cv::pencilSketch(src, dst1, dst2, sigma_s, sigma_r, shade_factor);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, dst1));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, dst2));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// stylization
TCL_CMD_IMPL(OpencvStylization) {
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src ?sigma_s? ?sigma_r?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    double sigma_s_tmp = 60, sigma_r_tmp = 0.45;
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &sigma_s_tmp);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_r_tmp);
    float sigma_s = static_cast<float>(sigma_s_tmp);
    float sigma_r = static_cast<float>(sigma_r_tmp);
    cv::Mat dst;
    cv::stylization(src, dst, sigma_s, sigma_r);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// decolor
TCL_CMD_IMPL(OpencvDecolor) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "src");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    cv::Mat grayscale, color_boost;
    cv::decolor(src, grayscale, color_boost);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, grayscale));
    Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, color_boost));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// detailEnhance
TCL_CMD_IMPL(OpencvDetailEnhance) {
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src ?sigma_s? ?sigma_r?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    double sigma_s_tmp = 10, sigma_r_tmp = 0.15;
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &sigma_s_tmp);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_r_tmp);
    float sigma_s = static_cast<float>(sigma_s_tmp);
    float sigma_r = static_cast<float>(sigma_r_tmp);
    cv::Mat dst;
    cv::detailEnhance(src, dst, sigma_s, sigma_r);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// edgePreservingFilter
TCL_CMD_IMPL(OpencvEdgePreservingFilter) {
    if (objc < 2 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src ?flags? ?sigma_s? ?sigma_r?");
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[1]);
    int flags = 1;
    double sigma_s_tmp = 60, sigma_r_tmp = 0.4;
    if (objc > 2) Tcl_GetIntFromObj(interp, objv[2], &flags);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_s_tmp);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &sigma_r_tmp);
    float sigma_s = static_cast<float>(sigma_s_tmp);
    float sigma_r = static_cast<float>(sigma_r_tmp);
    cv::Mat dst;
    cv::edgePreservingFilter(src, dst, flags, sigma_s, sigma_r);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// HDR and tonemap/merge/align/calibrate functions are object-based and require more extensive wrappers.
// For now, provide basic wrappers for MergeMertens, MergeDebevec, MergeRobertson, Tonemap, AlignMTB, CalibrateDebevec, CalibrateRobertson.
// These will use simple create/process/destroy patterns with handle management.

// --- HDR/tonemap/align/calibrate object handles ---
#include <unordered_map>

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

// MergeDebevec
static std::unordered_map<std::string, cv::Ptr<cv::MergeDebevec>> debevec_handles;
static int debevec_counter = 0;
TCL_CMD_IMPL(OpencvCreateMergeDebevec) {
    std::string handle = "debevec_" + std::to_string(++debevec_counter);
    debevec_handles[handle] = cv::createMergeDebevec();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMergeDebevecProcess) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "debevec_handle images times response");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = debevec_handles.find(handle);
    if (it == debevec_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MergeDebevec handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[2], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"images must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in images", TCL_STATIC);
            return TCL_ERROR;
        }
        images.push_back(img);
    }
    int timesLen; Tcl_Obj** timesElems;
    if (Tcl_ListObjGetElements(interp, objv[3], &timesLen, &timesElems) != TCL_OK || timesLen != listLen) {
        Tcl_SetResult(interp, (char*)"times must be a list of floats matching images", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<float> times;
    for (int i = 0; i < timesLen; ++i) {
        double t; if (Tcl_GetDoubleFromObj(interp, timesElems[i], &t) != TCL_OK) return TCL_ERROR;
        times.push_back((float)t);
    }
    cv::Mat response = MatWrapper::GetMatFromObj(interp, objv[4]);
    cv::Mat hdr;
    it->second->process(images, hdr, times, response);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, hdr));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyMergeDebevec) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "debevec_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    debevec_handles.erase(handle);
    return TCL_OK;
}
// MergeRobertson
static std::unordered_map<std::string, cv::Ptr<cv::MergeRobertson>> robertson_handles;
static int robertson_counter = 0;
TCL_CMD_IMPL(OpencvCreateMergeRobertson) {
    std::string handle = "robertson_" + std::to_string(++robertson_counter);
    robertson_handles[handle] = cv::createMergeRobertson();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMergeRobertsonProcess) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "robertson_handle images times response");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = robertson_handles.find(handle);
    if (it == robertson_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MergeRobertson handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[2], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"images must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in images", TCL_STATIC);
            return TCL_ERROR;
        }
        images.push_back(img);
    }
    int timesLen; Tcl_Obj** timesElems;
    if (Tcl_ListObjGetElements(interp, objv[3], &timesLen, &timesElems) != TCL_OK || timesLen != listLen) {
        Tcl_SetResult(interp, (char*)"times must be a list of floats matching images", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<float> times;
    for (int i = 0; i < timesLen; ++i) {
        double t; if (Tcl_GetDoubleFromObj(interp, timesElems[i], &t) != TCL_OK) return TCL_ERROR;
        times.push_back((float)t);
    }
    cv::Mat response = MatWrapper::GetMatFromObj(interp, objv[4]);
    cv::Mat hdr;
    it->second->process(images, hdr, times, response);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, hdr));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyMergeRobertson) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "robertson_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    robertson_handles.erase(handle);
    return TCL_OK;
}
// Tonemap
static std::unordered_map<std::string, cv::Ptr<cv::Tonemap>> tonemap_handles;
static int tonemap_counter = 0;
TCL_CMD_IMPL(OpencvCreateTonemap) {
    double gamma = 1.0;
    if (objc > 1) Tcl_GetDoubleFromObj(interp, objv[1], &gamma);
    std::string handle = "tonemap_" + std::to_string(++tonemap_counter);
    tonemap_handles[handle] = cv::createTonemap(gamma);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTonemapProcess) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemap_handle src");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = tonemap_handles.find(handle);
    if (it == tonemap_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid Tonemap handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat dst;
    it->second->process(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyTonemap) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemap_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    tonemap_handles.erase(handle);
    return TCL_OK;
}
// TonemapDrago
static std::unordered_map<std::string, cv::Ptr<cv::TonemapDrago>> tonemapdrago_handles;
static int tonemapdrago_counter = 0;
TCL_CMD_IMPL(OpencvCreateTonemapDrago) {
    double gamma = 1.0, saturation = 1.0, bias = 0.85;
    if (objc > 1) Tcl_GetDoubleFromObj(interp, objv[1], &gamma);
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &saturation);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &bias);
    std::string handle = "tonemapdrago_" + std::to_string(++tonemapdrago_counter);
    tonemapdrago_handles[handle] = cv::createTonemapDrago(gamma, saturation, bias);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTonemapDragoProcess) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemapdrago_handle src");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = tonemapdrago_handles.find(handle);
    if (it == tonemapdrago_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid TonemapDrago handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat dst;
    it->second->process(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyTonemapDrago) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemapdrago_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    tonemapdrago_handles.erase(handle);
    return TCL_OK;
}
// TonemapMantiuk
static std::unordered_map<std::string, cv::Ptr<cv::TonemapMantiuk>> tonemapmantiuk_handles;
static int tonemapmantiuk_counter = 0;
TCL_CMD_IMPL(OpencvCreateTonemapMantiuk) {
    double gamma = 1.0, scale = 0.7, saturation = 1.0;
    if (objc > 1) Tcl_GetDoubleFromObj(interp, objv[1], &gamma);
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &scale);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &saturation);
    std::string handle = "tonemapmantiuk_" + std::to_string(++tonemapmantiuk_counter);
    tonemapmantiuk_handles[handle] = cv::createTonemapMantiuk(gamma, scale, saturation);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTonemapMantiukProcess) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemapmantiuk_handle src");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = tonemapmantiuk_handles.find(handle);
    if (it == tonemapmantiuk_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid TonemapMantiuk handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat dst;
    it->second->process(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyTonemapMantiuk) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemapmantiuk_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    tonemapmantiuk_handles.erase(handle);
    return TCL_OK;
}
// TonemapReinhard
static std::unordered_map<std::string, cv::Ptr<cv::TonemapReinhard>> tonemapreinhard_handles;
static int tonemapreinhard_counter = 0;
TCL_CMD_IMPL(OpencvCreateTonemapReinhard) {
    double gamma = 1.0, intensity = 0.0, light_adapt = 1.0, color_adapt = 0.0;
    if (objc > 1) Tcl_GetDoubleFromObj(interp, objv[1], &gamma);
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &intensity);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &light_adapt);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &color_adapt);
    std::string handle = "tonemapreinhard_" + std::to_string(++tonemapreinhard_counter);
    tonemapreinhard_handles[handle] = cv::createTonemapReinhard(gamma, intensity, light_adapt, color_adapt);
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvTonemapReinhardProcess) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemapreinhard_handle src");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = tonemapreinhard_handles.find(handle);
    if (it == tonemapreinhard_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid TonemapReinhard handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, objv[2]);
    cv::Mat dst;
    it->second->process(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyTonemapReinhard) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "tonemapreinhard_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    tonemapreinhard_handles.erase(handle);
    return TCL_OK;
}
// AlignMTB
static std::unordered_map<std::string, cv::Ptr<cv::AlignMTB>> alignmtb_handles;
static int alignmtb_counter = 0;
TCL_CMD_IMPL(OpencvCreateAlignMTB) {
    std::string handle = "alignmtb_" + std::to_string(++alignmtb_counter);
    alignmtb_handles[handle] = cv::createAlignMTB();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvAlignMTBProcess) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "alignmtb_handle images");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = alignmtb_handles.find(handle);
    if (it == alignmtb_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid AlignMTB handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[2], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"images must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in images", TCL_STATIC);
            return TCL_ERROR;
        }
        images.push_back(img);
    }
    it->second->process(images, images);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& img : images) {
        Tcl_ListObjAppendElement(interp, result, MatWrapper::CreateTclObj(interp, img));
    }
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyAlignMTB) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "alignmtb_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    alignmtb_handles.erase(handle);
    return TCL_OK;
}
// CalibrateDebevec
static std::unordered_map<std::string, cv::Ptr<cv::CalibrateDebevec>> calibratedebevec_handles;
static int calibratedebevec_counter = 0;
TCL_CMD_IMPL(OpencvCreateCalibrateDebevec) {
    std::string handle = "calibratedebevec_" + std::to_string(++calibratedebevec_counter);
    calibratedebevec_handles[handle] = cv::createCalibrateDebevec();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvCalibrateDebevecProcess) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "calibratedebevec_handle images times");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = calibratedebevec_handles.find(handle);
    if (it == calibratedebevec_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid CalibrateDebevec handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[2], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"images must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in images", TCL_STATIC);
            return TCL_ERROR;
        }
        images.push_back(img);
    }
    int timesLen; Tcl_Obj** timesElems;
    if (Tcl_ListObjGetElements(interp, objv[3], &timesLen, &timesElems) != TCL_OK || timesLen != listLen) {
        Tcl_SetResult(interp, (char*)"times must be a list of floats matching images", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<float> times;
    for (int i = 0; i < timesLen; ++i) {
        double t; if (Tcl_GetDoubleFromObj(interp, timesElems[i], &t) != TCL_OK) return TCL_ERROR;
        times.push_back((float)t);
    }
    cv::Mat response;
    it->second->process(images, response, times);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, response));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyCalibrateDebevec) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "calibratedebevec_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    calibratedebevec_handles.erase(handle);
    return TCL_OK;
}
// CalibrateRobertson
static std::unordered_map<std::string, cv::Ptr<cv::CalibrateRobertson>> calibraterobertson_handles;
static int calibraterobertson_counter = 0;
TCL_CMD_IMPL(OpencvCreateCalibrateRobertson) {
    std::string handle = "calibraterobertson_" + std::to_string(++calibraterobertson_counter);
    calibraterobertson_handles[handle] = cv::createCalibrateRobertson();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvCalibrateRobertsonProcess) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "calibraterobertson_handle images times");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = calibraterobertson_handles.find(handle);
    if (it == calibraterobertson_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid CalibrateRobertson handle", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[2], &listLen, &listElems) != TCL_OK || listLen < 1) {
        Tcl_SetResult(interp, (char*)"images must be a list of image handles", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) {
            Tcl_SetResult(interp, (char*)"Invalid image in images", TCL_STATIC);
            return TCL_ERROR;
        }
        images.push_back(img);
    }
    int timesLen; Tcl_Obj** timesElems;
    if (Tcl_ListObjGetElements(interp, objv[3], &timesLen, &timesElems) != TCL_OK || timesLen != listLen) {
        Tcl_SetResult(interp, (char*)"times must be a list of floats matching images", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<float> times;
    for (int i = 0; i < timesLen; ++i) {
        double t; if (Tcl_GetDoubleFromObj(interp, timesElems[i], &t) != TCL_OK) return TCL_ERROR;
        times.push_back((float)t);
    }
    cv::Mat response;
    it->second->process(images, response, times);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, response));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyCalibrateRobertson) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "calibraterobertson_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    calibraterobertson_handles.erase(handle);
    return TCL_OK;
}

extern "C" {
int OpencvCreateMergeMertens_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int OpencvMergeMertensProcess_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
int OpencvDestroyMergeMertens_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) { Tcl_SetResult(interp, (char*)"not implemented", TCL_STATIC); return TCL_ERROR; }
}

// Registration function for photo commands
void RegisterPhotoCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::photo::fastNlMeansDenoising", OpencvFastNlMeansDenoising_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::fastNlMeansDenoisingColored", OpencvFastNlMeansDenoisingColored_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::fastNlMeansDenoisingMulti", OpencvFastNlMeansDenoisingMulti_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::fastNlMeansDenoisingColoredMulti", OpencvFastNlMeansDenoisingColoredMulti_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::denoise_TVL1", OpencvDenoiseTVL1_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::inpaint", OpencvInpaint_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::seamlessClone", OpencvSeamlessClone_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::colorChange", OpencvColorChange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::illuminationChange", OpencvIlluminationChange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::textureFlattening", OpencvTextureFlattening_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::pencilSketch", OpencvPencilSketch_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::stylization", OpencvStylization_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::decolor", OpencvDecolor_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::detailEnhance", OpencvDetailEnhance_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::edgePreservingFilter", OpencvEdgePreservingFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createMergeMertens", OpencvCreateMergeMertens_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::mergeMertensProcess", OpencvMergeMertensProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyMergeMertens", OpencvDestroyMergeMertens_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createMergeDebevec", OpencvCreateMergeDebevec_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::mergeDebevecProcess", OpencvMergeDebevecProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyMergeDebevec", OpencvDestroyMergeDebevec_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createMergeRobertson", OpencvCreateMergeRobertson_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::mergeRobertsonProcess", OpencvMergeRobertsonProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyMergeRobertson", OpencvDestroyMergeRobertson_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createTonemap", OpencvCreateTonemap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::tonemapProcess", OpencvTonemapProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyTonemap", OpencvDestroyTonemap_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createTonemapDrago", OpencvCreateTonemapDrago_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::tonemapDragoProcess", OpencvTonemapDragoProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyTonemapDrago", OpencvDestroyTonemapDrago_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createTonemapMantiuk", OpencvCreateTonemapMantiuk_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::tonemapMantiukProcess", OpencvTonemapMantiukProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyTonemapMantiuk", OpencvDestroyTonemapMantiuk_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createTonemapReinhard", OpencvCreateTonemapReinhard_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::tonemapReinhardProcess", OpencvTonemapReinhardProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyTonemapReinhard", OpencvDestroyTonemapReinhard_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createAlignMTB", OpencvCreateAlignMTB_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::alignMTBProcess", OpencvAlignMTBProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyAlignMTB", OpencvDestroyAlignMTB_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createCalibrateDebevec", OpencvCreateCalibrateDebevec_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::calibrateDebevecProcess", OpencvCalibrateDebevecProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyCalibrateDebevec", OpencvDestroyCalibrateDebevec_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::createCalibrateRobertson", OpencvCreateCalibrateRobertson_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::calibrateRobertsonProcess", OpencvCalibrateRobertsonProcess_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::photo::destroyCalibrateRobertson", OpencvDestroyCalibrateRobertson_Cmd, nullptr, nullptr);
} 