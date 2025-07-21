#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/photo.hpp>
#include <vector>
#include <string>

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
    float h; if (Tcl_GetDoubleFromObj(interp, objv[2], &h) != TCL_OK) return TCL_ERROR;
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
    float h, hColor;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &h) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &hColor) != TCL_OK) return TCL_ERROR;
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
    float h;
    if (Tcl_GetIntFromObj(interp, objv[2], &imgToDenoiseIndex) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &temporalWindowSize) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[4], &h) != TCL_OK) return TCL_ERROR;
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
    float h, hColor;
    if (Tcl_GetIntFromObj(interp, objv[2], &imgToDenoiseIndex) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &temporalWindowSize) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[4], &h) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetDoubleFromObj(interp, objv[5], &hColor) != TCL_OK) return TCL_ERROR;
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
    float red_mul = 1.0f, green_mul = 1.0f, blue_mul = 1.0f;
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &red_mul);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &green_mul);
    if (objc > 5) Tcl_GetDoubleFromObj(interp, objv[5], &blue_mul);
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
    float alpha = 0.2f, beta = 0.4f;
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &alpha);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &beta);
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
    float low_threshold = 30, high_threshold = 45;
    int kernel_size = 3;
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &low_threshold);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &high_threshold);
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
    float sigma_s = 60, sigma_r = 0.07f, shade_factor = 0.02f;
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &sigma_s);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_r);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &shade_factor);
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
    float sigma_s = 60, sigma_r = 0.45f;
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &sigma_s);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_r);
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
    float sigma_s = 10, sigma_r = 0.15f;
    if (objc > 2) Tcl_GetDoubleFromObj(interp, objv[2], &sigma_s);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_r);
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
    float sigma_s = 60, sigma_r = 0.4f;
    if (objc > 2) Tcl_GetIntFromObj(interp, objv[2], &flags);
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &sigma_s);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &sigma_r);
    cv::Mat dst;
    cv::edgePreservingFilter(src, dst, flags, sigma_s, sigma_r);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// HDR and tonemap/merge/align/calibrate functions are object-based and require more extensive wrappers.
// For now, provide basic wrappers for MergeMertens, MergeDebevec, MergeRobertson, Tonemap, AlignMTB, CalibrateDebevec, CalibrateRobertson.
// These will use simple create/process/destroy patterns with handle management.

#include <unordered_map>

static std::unordered_map<std::string, cv::Ptr<cv::MergeMertens>> mertens_handles;
static int mertens_counter = 0;
TCL_CMD_IMPL(OpencvCreateMergeMertens) {
    std::string handle = "mertens_" + std::to_string(++mertens_counter);
    mertens_handles[handle] = cv::createMergeMertens();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvMergeMertensProcess) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "mertens_handle images");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    auto it = mertens_handles.find(handle);
    if (it == mertens_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid MergeMertens handle", TCL_STATIC);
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
    cv::Mat fusion;
    it->second->process(images, fusion);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, fusion));
    return TCL_OK;
}
TCL_CMD_IMPL(OpencvDestroyMergeMertens) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mertens_handle");
        return TCL_ERROR;
    }
    const char* handle = Tcl_GetString(objv[1]);
    mertens_handles.erase(handle);
    return TCL_OK;
}
// Similar wrappers would be created for MergeDebevec, MergeRobertson, Tonemap, AlignMTB, CalibrateDebevec, CalibrateRobertson, etc.
// ...

void RegisterPhotoCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::fastNlMeansDenoising", OpencvFastNlMeansDenoising, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastNlMeansDenoisingColored", OpencvFastNlMeansDenoisingColored, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastNlMeansDenoisingMulti", OpencvFastNlMeansDenoisingMulti, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastNlMeansDenoisingColoredMulti", OpencvFastNlMeansDenoisingColoredMulti, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::denoise_TVL1", OpencvDenoiseTVL1, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::inpaint", OpencvInpaint, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::seamlessClone", OpencvSeamlessClone, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::colorChange", OpencvColorChange, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::illuminationChange", OpencvIlluminationChange, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::textureFlattening", OpencvTextureFlattening, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::pencilSketch", OpencvPencilSketch, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::stylization", OpencvStylization, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::decolor", OpencvDecolor, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::detailEnhance", OpencvDetailEnhance, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::edgePreservingFilter", OpencvEdgePreservingFilter, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createMergeMertens", OpencvCreateMergeMertens, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::mergeMertensProcess", OpencvMergeMertensProcess, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::destroyMergeMertens", OpencvDestroyMergeMertens, nullptr, nullptr);
    // ... Register other HDR/tonemap/align/calibrate commands here ...
} 