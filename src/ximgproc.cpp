#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/ximgproc.hpp>
#include <string>
#include <unordered_map>

// Skeleton: opencv::ximgprocVersion
TCL_CMD_IMPL(OpencvXimgprocVersion) {
    if (objc != 1) {
        Tcl_WrongNumArgs(interp, 1, objv, "");
        return TCL_ERROR;
    }
    Tcl_SetObjResult(interp, Tcl_NewStringObj(CV_VERSION, -1));
    return TCL_OK;
}

// Helper: parse named parameters from TCL dict or option list
static int parse_named_args(Tcl_Interp* interp, int objc, Tcl_Obj* const objv[], std::map<std::string, Tcl_Obj*>& args) {
    if (objc == 2 && Tcl_DictObjSize(interp, objv[1], nullptr) == TCL_OK) {
        // Dict style
        Tcl_DictSearch search; Tcl_Obj *key, *value; int done;
        if (Tcl_DictObjFirst(interp, objv[1], &search, &key, &value, &done) != TCL_OK) return TCL_ERROR;
        while (!done) {
            args[Tcl_GetString(key)] = value;
            Tcl_DictObjNext(&search, &key, &value, &done);
        }
        Tcl_DictObjDone(&search);
        return TCL_OK;
    } else {
        // Option style: -param value ...
        for (int i=1; i+1<objc; i+=2) {
            args[Tcl_GetString(objv[i])] = objv[i+1];
        }
        return TCL_OK;
    }
}

// opencv::niBlackThreshold -src mat -maxValue double -type int -blockSize int -k double ?-binarizationMethod int? ?-r double?
TCL_CMD_IMPL(OpencvNiBlackThreshold) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-maxValue") || !args.count("-type") || !args.count("-blockSize") || !args.count("-k")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    double maxValue, k, r = 128;
    int type, blockSize, binarizationMethod = cv::ximgproc::BINARIZATION_NIBLACK;
    Tcl_GetDoubleFromObj(interp, args["-maxValue"], &maxValue);
    Tcl_GetIntFromObj(interp, args["-type"], &type);
    Tcl_GetIntFromObj(interp, args["-blockSize"], &blockSize);
    Tcl_GetDoubleFromObj(interp, args["-k"], &k);
    if (args.count("-binarizationMethod")) Tcl_GetIntFromObj(interp, args["-binarizationMethod"], &binarizationMethod);
    if (args.count("-r")) Tcl_GetDoubleFromObj(interp, args["-r"], &r);
    cv::Mat dst;
    cv::ximgproc::niBlackThreshold(src, dst, maxValue, type, blockSize, k, binarizationMethod, r);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::thinning -src mat ?-thinningType int?
TCL_CMD_IMPL(OpencvThinning) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) { Tcl_SetResult(interp, (char*)"Missing -src", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int thinningType = cv::ximgproc::THINNING_ZHANGSUEN;
    if (args.count("-thinningType")) Tcl_GetIntFromObj(interp, args["-thinningType"], &thinningType);
    cv::Mat dst;
    cv::ximgproc::thinning(src, dst, thinningType);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::anisotropicDiffusion -src mat -alpha float -K float -niters int
TCL_CMD_IMPL(OpencvAnisotropicDiffusion) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-alpha") || !args.count("-K") || !args.count("-niters")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    float alpha, K;
    int niters;
    double dtmp;
    Tcl_GetDoubleFromObj(interp, args["-alpha"], &dtmp); alpha = dtmp;
    Tcl_GetDoubleFromObj(interp, args["-K"], &dtmp); K = dtmp;
    Tcl_GetIntFromObj(interp, args["-niters"], &niters);
    cv::Mat dst;
    cv::ximgproc::anisotropicDiffusion(src, dst, alpha, K, niters);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::dtFilter -guide mat -src mat -sigmaSpatial double -sigmaColor double ?-mode int? ?-numIters int?
TCL_CMD_IMPL(OpencvDtFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-guide") || !args.count("-src") || !args.count("-sigmaSpatial") || !args.count("-sigmaColor")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat guide = MatWrapper::GetMatFromObj(interp, args["-guide"]);
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    double sigmaSpatial, sigmaColor;
    int mode = cv::ximgproc::DTF_NC, numIters = 3;
    Tcl_GetDoubleFromObj(interp, args["-sigmaSpatial"], &sigmaSpatial);
    Tcl_GetDoubleFromObj(interp, args["-sigmaColor"], &sigmaColor);
    if (args.count("-mode")) Tcl_GetIntFromObj(interp, args["-mode"], &mode);
    if (args.count("-numIters")) Tcl_GetIntFromObj(interp, args["-numIters"], &numIters);
    cv::Mat dst;
    cv::ximgproc::dtFilter(guide, src, dst, sigmaSpatial, sigmaColor, mode, numIters);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::guidedFilter -guide mat -src mat -radius int -eps double ?-dDepth int?
TCL_CMD_IMPL(OpencvGuidedFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-guide") || !args.count("-src") || !args.count("-radius") || !args.count("-eps")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat guide = MatWrapper::GetMatFromObj(interp, args["-guide"]);
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int radius, dDepth = -1;
    double eps;
    Tcl_GetIntFromObj(interp, args["-radius"], &radius);
    Tcl_GetDoubleFromObj(interp, args["-eps"], &eps);
    if (args.count("-dDepth")) Tcl_GetIntFromObj(interp, args["-dDepth"], &dDepth);
    cv::Mat dst;
    cv::ximgproc::guidedFilter(guide, src, dst, radius, eps, dDepth);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::amFilter -joint mat -src mat -sigmaS double -sigmaR double ?-adjustOutliers bool?
TCL_CMD_IMPL(OpencvAmFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-joint") || !args.count("-src") || !args.count("-sigmaS") || !args.count("-sigmaR")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat joint = MatWrapper::GetMatFromObj(interp, args["-joint"]);
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    double sigmaS, sigmaR;
    int adjustOutliers = 0;
    Tcl_GetDoubleFromObj(interp, args["-sigmaS"], &sigmaS);
    Tcl_GetDoubleFromObj(interp, args["-sigmaR"], &sigmaR);
    if (args.count("-adjustOutliers")) Tcl_GetIntFromObj(interp, args["-adjustOutliers"], &adjustOutliers);
    cv::Mat dst;
    cv::ximgproc::amFilter(joint, src, dst, sigmaS, sigmaR, adjustOutliers != 0);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::jointBilateralFilter -joint mat -src mat -d int -sigmaColor double -sigmaSpace double ?-borderType int?
TCL_CMD_IMPL(OpencvJointBilateralFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-joint") || !args.count("-src") || !args.count("-d") || !args.count("-sigmaColor") || !args.count("-sigmaSpace")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat joint = MatWrapper::GetMatFromObj(interp, args["-joint"]);
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int d, borderType = cv::BORDER_DEFAULT;
    double sigmaColor, sigmaSpace;
    Tcl_GetIntFromObj(interp, args["-d"], &d);
    Tcl_GetDoubleFromObj(interp, args["-sigmaColor"], &sigmaColor);
    Tcl_GetDoubleFromObj(interp, args["-sigmaSpace"], &sigmaSpace);
    if (args.count("-borderType")) Tcl_GetIntFromObj(interp, args["-borderType"], &borderType);
    cv::Mat dst;
    cv::ximgproc::jointBilateralFilter(joint, src, dst, d, sigmaColor, sigmaSpace, borderType);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::bilateralTextureFilter -src mat ?-fr int? ?-numIter int? ?-sigmaAlpha double? ?-sigmaAvg double?
TCL_CMD_IMPL(OpencvBilateralTextureFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) { Tcl_SetResult(interp, (char*)"Missing -src", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int fr = 3, numIter = 1;
    double sigmaAlpha = -1., sigmaAvg = -1.;
    if (args.count("-fr")) Tcl_GetIntFromObj(interp, args["-fr"], &fr);
    if (args.count("-numIter")) Tcl_GetIntFromObj(interp, args["-numIter"], &numIter);
    if (args.count("-sigmaAlpha")) Tcl_GetDoubleFromObj(interp, args["-sigmaAlpha"], &sigmaAlpha);
    if (args.count("-sigmaAvg")) Tcl_GetDoubleFromObj(interp, args["-sigmaAvg"], &sigmaAvg);
    cv::Mat dst;
    cv::ximgproc::bilateralTextureFilter(src, dst, fr, numIter, sigmaAlpha, sigmaAvg);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::rollingGuidanceFilter -src mat ?-d int? ?-sigmaColor double? ?-sigmaSpace double? ?-numOfIter int? ?-borderType int?
TCL_CMD_IMPL(OpencvRollingGuidanceFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) { Tcl_SetResult(interp, (char*)"Missing -src", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int d = -1, numOfIter = 4, borderType = cv::BORDER_DEFAULT;
    double sigmaColor = 25, sigmaSpace = 3;
    if (args.count("-d")) Tcl_GetIntFromObj(interp, args["-d"], &d);
    if (args.count("-sigmaColor")) Tcl_GetDoubleFromObj(interp, args["-sigmaColor"], &sigmaColor);
    if (args.count("-sigmaSpace")) Tcl_GetDoubleFromObj(interp, args["-sigmaSpace"], &sigmaSpace);
    if (args.count("-numOfIter")) Tcl_GetIntFromObj(interp, args["-numOfIter"], &numOfIter);
    if (args.count("-borderType")) Tcl_GetIntFromObj(interp, args["-borderType"], &borderType);
    cv::Mat dst;
    cv::ximgproc::rollingGuidanceFilter(src, dst, d, sigmaColor, sigmaSpace, numOfIter, borderType);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::fastBilateralSolverFilter -guide mat -src mat -confidence mat -sigmaSpatial double -sigmaLuma double -sigmaChroma double ?-lambda double? ?-numIter int? ?-maxTol double?
TCL_CMD_IMPL(OpencvFastBilateralSolverFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-guide") || !args.count("-src") || !args.count("-confidence") || !args.count("-sigmaSpatial") || !args.count("-sigmaLuma") || !args.count("-sigmaChroma")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat guide = MatWrapper::GetMatFromObj(interp, args["-guide"]);
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    cv::Mat confidence = MatWrapper::GetMatFromObj(interp, args["-confidence"]);
    double sigmaSpatial, sigmaLuma, sigmaChroma, lambda = 128.0, maxTol = 1e-5;
    int numIter = 25;
    Tcl_GetDoubleFromObj(interp, args["-sigmaSpatial"], &sigmaSpatial);
    Tcl_GetDoubleFromObj(interp, args["-sigmaLuma"], &sigmaLuma);
    Tcl_GetDoubleFromObj(interp, args["-sigmaChroma"], &sigmaChroma);
    if (args.count("-lambda")) Tcl_GetDoubleFromObj(interp, args["-lambda"], &lambda);
    if (args.count("-numIter")) Tcl_GetIntFromObj(interp, args["-numIter"], &numIter);
    if (args.count("-maxTol")) Tcl_GetDoubleFromObj(interp, args["-maxTol"], &maxTol);
    cv::Mat dst;
    cv::ximgproc::fastBilateralSolverFilter(guide, src, confidence, dst, sigmaSpatial, sigmaLuma, sigmaChroma, lambda, numIter, maxTol);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::fastGlobalSmootherFilter -guide mat -src mat -lambda double -sigmaColor double ?-lambdaAttenuation double? ?-numIter int?
TCL_CMD_IMPL(OpencvFastGlobalSmootherFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-guide") || !args.count("-src") || !args.count("-lambda") || !args.count("-sigmaColor")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat guide = MatWrapper::GetMatFromObj(interp, args["-guide"]);
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    double lambda, sigmaColor, lambdaAttenuation = 0.25;
    int numIter = 3;
    Tcl_GetDoubleFromObj(interp, args["-lambda"], &lambda);
    Tcl_GetDoubleFromObj(interp, args["-sigmaColor"], &sigmaColor);
    if (args.count("-lambdaAttenuation")) Tcl_GetDoubleFromObj(interp, args["-lambdaAttenuation"], &lambdaAttenuation);
    if (args.count("-numIter")) Tcl_GetIntFromObj(interp, args["-numIter"], &numIter);
    cv::Mat dst;
    cv::ximgproc::fastGlobalSmootherFilter(guide, src, dst, lambda, sigmaColor, lambdaAttenuation, numIter);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::l0Smooth -src mat ?-lambda double? ?-kappa double?
TCL_CMD_IMPL(OpencvL0Smooth) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) { Tcl_SetResult(interp, (char*)"Missing -src", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    double lambda = 0.02, kappa = 2.0;
    if (args.count("-lambda")) Tcl_GetDoubleFromObj(interp, args["-lambda"], &lambda);
    if (args.count("-kappa")) Tcl_GetDoubleFromObj(interp, args["-kappa"], &kappa);
    cv::Mat dst;
    cv::ximgproc::l0Smooth(src, dst, lambda, kappa);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::weightedMedianFilter -joint mat -src mat -r int ?-sigma double? ?-weightType int? ?-mask mat?
TCL_CMD_IMPL(OpencvWeightedMedianFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-joint") || !args.count("-src") || !args.count("-r")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat joint = MatWrapper::GetMatFromObj(interp, args["-joint"]);
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int r;
    double sigma = 25.5;
    int weightType = cv::ximgproc::WMF_EXP;
    cv::Mat mask;
    Tcl_GetIntFromObj(interp, args["-r"], &r);
    if (args.count("-sigma")) Tcl_GetDoubleFromObj(interp, args["-sigma"], &sigma);
    if (args.count("-weightType")) Tcl_GetIntFromObj(interp, args["-weightType"], &weightType);
    if (args.count("-mask")) mask = MatWrapper::GetMatFromObj(interp, args["-mask"]);
    cv::Mat dst;
    if (mask.empty())
        cv::ximgproc::weightedMedianFilter(joint, src, dst, r, sigma, weightType);
    else
        cv::ximgproc::weightedMedianFilter(joint, src, dst, r, sigma, weightType, mask);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// Handle management for SuperpixelSLIC objects
static std::unordered_map<std::string, cv::Ptr<cv::ximgproc::SuperpixelSLIC>> slic_handles;
static int slic_counter = 0;

// opencv::createSuperpixelSLIC -image mat ?-algorithm int? ?-regionSize int? ?-ruler float?
TCL_CMD_IMPL(OpencvCreateSuperpixelSLIC) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image")) { Tcl_SetResult(interp, (char*)"Missing -image", TCL_STATIC); return TCL_ERROR; }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    int algorithm = cv::ximgproc::SLICO, regionSize = 10;
    double ruler = 10.0;
    if (args.count("-algorithm")) Tcl_GetIntFromObj(interp, args["-algorithm"], &algorithm);
    if (args.count("-regionSize")) Tcl_GetIntFromObj(interp, args["-regionSize"], &regionSize);
    if (args.count("-ruler")) Tcl_GetDoubleFromObj(interp, args["-ruler"], &ruler);
    auto slic = cv::ximgproc::createSuperpixelSLIC(image, algorithm, regionSize, ruler);
    std::string handle = "slic_" + std::to_string(++slic_counter);
    slic_handles[handle] = slic;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::superpixelSLICIterate -handle string ?-numIterations int?
TCL_CMD_IMPL(OpencvSuperpixelSLICIterate) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!slic_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SLIC handle", TCL_STATIC); return TCL_ERROR; }
    int numIterations = 10;
    if (args.count("-numIterations")) Tcl_GetIntFromObj(interp, args["-numIterations"], &numIterations);
    slic_handles[handle]->iterate(numIterations);
    return TCL_OK;
}

// opencv::superpixelSLICGetLabels -handle string
TCL_CMD_IMPL(OpencvSuperpixelSLICGetLabels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!slic_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SLIC handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat labels;
    slic_handles[handle]->getLabels(labels);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, labels));
    return TCL_OK;
}

// opencv::superpixelSLICGetLabelContourMask -handle string ?-thickLine bool?
TCL_CMD_IMPL(OpencvSuperpixelSLICGetLabelContourMask) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!slic_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SLIC handle", TCL_STATIC); return TCL_ERROR; }
    bool thickLine = true;
    if (args.count("-thickLine")) {
        int val = 1;
        Tcl_GetIntFromObj(interp, args["-thickLine"], &val);
        thickLine = (val != 0);
    }
    cv::Mat mask;
    slic_handles[handle]->getLabelContourMask(mask, thickLine);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, mask));
    return TCL_OK;
}

// opencv::superpixelSLICGetNumberOfSuperpixels -handle string
TCL_CMD_IMPL(OpencvSuperpixelSLICGetNumberOfSuperpixels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!slic_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SLIC handle", TCL_STATIC); return TCL_ERROR; }
    int n = slic_handles[handle]->getNumberOfSuperpixels();
    Tcl_SetObjResult(interp, Tcl_NewIntObj(n));
    return TCL_OK;
}

// opencv::superpixelSLICEnforceLabelConnectivity -handle string ?-minElementSize int?
TCL_CMD_IMPL(OpencvSuperpixelSLICEnforceLabelConnectivity) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!slic_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SLIC handle", TCL_STATIC); return TCL_ERROR; }
    int minElementSize = 25;
    if (args.count("-minElementSize")) Tcl_GetIntFromObj(interp, args["-minElementSize"], &minElementSize);
    slic_handles[handle]->enforceLabelConnectivity(minElementSize);
    return TCL_OK;
}

// Handle management for SuperpixelLSC objects
static std::unordered_map<std::string, cv::Ptr<cv::ximgproc::SuperpixelLSC>> lsc_handles;
static int lsc_counter = 0;

// opencv::createSuperpixelLSC -image mat ?-regionSize int? ?-ratio float?
TCL_CMD_IMPL(OpencvCreateSuperpixelLSC) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image")) { Tcl_SetResult(interp, (char*)"Missing -image", TCL_STATIC); return TCL_ERROR; }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    int regionSize = 10;
    double ratio = 0.075;
    if (args.count("-regionSize")) Tcl_GetIntFromObj(interp, args["-regionSize"], &regionSize);
    if (args.count("-ratio")) Tcl_GetDoubleFromObj(interp, args["-ratio"], &ratio);
    auto lsc = cv::ximgproc::createSuperpixelLSC(image, regionSize, ratio);
    std::string handle = "lsc_" + std::to_string(++lsc_counter);
    lsc_handles[handle] = lsc;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::superpixelLSCIterate -handle string ?-numIterations int?
TCL_CMD_IMPL(OpencvSuperpixelLSCIterate) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!lsc_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid LSC handle", TCL_STATIC); return TCL_ERROR; }
    int numIterations = 10;
    if (args.count("-numIterations")) Tcl_GetIntFromObj(interp, args["-numIterations"], &numIterations);
    lsc_handles[handle]->iterate(numIterations);
    return TCL_OK;
}

// opencv::superpixelLSCGetLabels -handle string
TCL_CMD_IMPL(OpencvSuperpixelLSCGetLabels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!lsc_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid LSC handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat labels;
    lsc_handles[handle]->getLabels(labels);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, labels));
    return TCL_OK;
}

// opencv::superpixelLSCGetLabelContourMask -handle string ?-thickLine bool?
TCL_CMD_IMPL(OpencvSuperpixelLSCGetLabelContourMask) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!lsc_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid LSC handle", TCL_STATIC); return TCL_ERROR; }
    bool thickLine = true;
    if (args.count("-thickLine")) {
        int val = 1;
        Tcl_GetIntFromObj(interp, args["-thickLine"], &val);
        thickLine = (val != 0);
    }
    cv::Mat mask;
    lsc_handles[handle]->getLabelContourMask(mask, thickLine);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, mask));
    return TCL_OK;
}

// opencv::superpixelLSCGetNumberOfSuperpixels -handle string
TCL_CMD_IMPL(OpencvSuperpixelLSCGetNumberOfSuperpixels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!lsc_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid LSC handle", TCL_STATIC); return TCL_ERROR; }
    int n = lsc_handles[handle]->getNumberOfSuperpixels();
    Tcl_SetObjResult(interp, Tcl_NewIntObj(n));
    return TCL_OK;
}

// opencv::superpixelLSCEnforceLabelConnectivity -handle string
TCL_CMD_IMPL(OpencvSuperpixelLSCEnforceLabelConnectivity) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!lsc_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid LSC handle", TCL_STATIC); return TCL_ERROR; }
    lsc_handles[handle]->enforceLabelConnectivity();
    return TCL_OK;
}

// Handle management for FastLineDetector objects
static std::unordered_map<std::string, cv::Ptr<cv::ximgproc::FastLineDetector>> fld_handles;
static int fld_counter = 0;

// opencv::createFastLineDetector ?-lengthThreshold int? ?-distanceThreshold float? ?-cannyTh1 double? ?-cannyTh2 double? ?-cannyApertureSize int? ?-doMerge bool?
TCL_CMD_IMPL(OpencvCreateFastLineDetector) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    int lengthThreshold = 10, cannyApertureSize = 3;
    float distanceThreshold = 1.414213562f;
    double cannyTh1 = 50.0, cannyTh2 = 50.0;
    int doMerge = 0;
    if (args.count("-lengthThreshold")) Tcl_GetIntFromObj(interp, args["-lengthThreshold"], &lengthThreshold);
    if (args.count("-distanceThreshold")) {
        double tmp; Tcl_GetDoubleFromObj(interp, args["-distanceThreshold"], &tmp); distanceThreshold = tmp;
    }
    if (args.count("-cannyTh1")) Tcl_GetDoubleFromObj(interp, args["-cannyTh1"], &cannyTh1);
    if (args.count("-cannyTh2")) Tcl_GetDoubleFromObj(interp, args["-cannyTh2"], &cannyTh2);
    if (args.count("-cannyApertureSize")) Tcl_GetIntFromObj(interp, args["-cannyApertureSize"], &cannyApertureSize);
    if (args.count("-doMerge")) Tcl_GetIntFromObj(interp, args["-doMerge"], &doMerge);
    auto fld = cv::ximgproc::createFastLineDetector(lengthThreshold, distanceThreshold, cannyTh1, cannyTh2, cannyApertureSize, doMerge != 0);
    std::string handle = "fld_" + std::to_string(++fld_counter);
    fld_handles[handle] = fld;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::fastLineDetectorDetect -handle string -image mat
TCL_CMD_IMPL(OpencvFastLineDetectorDetect) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!fld_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid FLD handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    std::vector<cv::Vec4f> lines;
    fld_handles[handle]->detect(image, lines);
    // Convert lines to TCL list of lists
    Tcl_Obj* tclLines = Tcl_NewListObj(0, nullptr);
    for (const auto& l : lines) {
        Tcl_Obj* tclLine = Tcl_NewListObj(0, nullptr);
        for (int i = 0; i < 4; ++i) Tcl_ListObjAppendElement(interp, tclLine, Tcl_NewDoubleObj(l[i]));
        Tcl_ListObjAppendElement(interp, tclLines, tclLine);
    }
    Tcl_SetObjResult(interp, tclLines);
    return TCL_OK;
}

// opencv::fastLineDetectorDrawSegments -handle string -image mat -lines list ?-drawArrow bool? ?-lineColor list? ?-lineThickness int?
TCL_CMD_IMPL(OpencvFastLineDetectorDrawSegments) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image") || !args.count("-lines")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!fld_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid FLD handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    // Parse lines from TCL list
    int nLines;
    Tcl_Obj** tclLines;
    if (Tcl_ListObjGetElements(interp, args["-lines"], &nLines, &tclLines) != TCL_OK) return TCL_ERROR;
    std::vector<cv::Vec4f> lines;
    for (int i = 0; i < nLines; ++i) {
        int nVals; Tcl_Obj** tclVals;
        if (Tcl_ListObjGetElements(interp, tclLines[i], &nVals, &tclVals) != TCL_OK || nVals != 4) return TCL_ERROR;
        cv::Vec4f l;
        for (int j = 0; j < 4; ++j) {
            double v; Tcl_GetDoubleFromObj(interp, tclVals[j], &v); l[j] = v;
        }
        lines.push_back(l);
    }
    int drawArrow = 0, lineThickness = 1;
    cv::Scalar lineColor(0, 0, 255);
    if (args.count("-drawArrow")) Tcl_GetIntFromObj(interp, args["-drawArrow"], &drawArrow);
    if (args.count("-lineColor")) {
        int nColor; Tcl_Obj** tclColor;
        if (Tcl_ListObjGetElements(interp, args["-lineColor"], &nColor, &tclColor) == TCL_OK && nColor == 3) {
            double b, g, r;
            Tcl_GetDoubleFromObj(interp, tclColor[0], &b);
            Tcl_GetDoubleFromObj(interp, tclColor[1], &g);
            Tcl_GetDoubleFromObj(interp, tclColor[2], &r);
            lineColor = cv::Scalar(b, g, r);
        }
    }
    if (args.count("-lineThickness")) Tcl_GetIntFromObj(interp, args["-lineThickness"], &lineThickness);
    fld_handles[handle]->drawSegments(image, lines, drawArrow != 0, lineColor, lineThickness);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, image));
    return TCL_OK;
}

// opencv::fastLineDetectorRelease -handle string
TCL_CMD_IMPL(OpencvFastLineDetectorRelease) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    fld_handles.erase(handle);
    return TCL_OK;
}

// opencv::ridgeFilter -src mat ?-ddepth int? ?-dx int? ?-dy int? ?-ksize int? ?-outType int? ?-scale double? ?-delta double?
TCL_CMD_IMPL(OpencvRidgeFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) { Tcl_SetResult(interp, (char*)"Missing -src", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int ddepth = -1, dx = 2, dy = 0, ksize = 3, outType = -1;
    double scale = 1.0, delta = 0.0;
    if (args.count("-ddepth")) Tcl_GetIntFromObj(interp, args["-ddepth"], &ddepth);
    if (args.count("-dx")) Tcl_GetIntFromObj(interp, args["-dx"], &dx);
    if (args.count("-dy")) Tcl_GetIntFromObj(interp, args["-dy"], &dy);
    if (args.count("-ksize")) Tcl_GetIntFromObj(interp, args["-ksize"], &ksize);
    if (args.count("-outType")) Tcl_GetIntFromObj(interp, args["-outType"], &outType);
    if (args.count("-scale")) Tcl_GetDoubleFromObj(interp, args["-scale"], &scale);
    if (args.count("-delta")) Tcl_GetDoubleFromObj(interp, args["-delta"], &delta);
    cv::Mat dst;
    cv::ximgproc::RidgeDetectionFilter::create(ddepth, dx, dy, ksize, outType, scale, delta)->getRidgeFilteredImage(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::brightEdges -src mat
TCL_CMD_IMPL(OpencvBrightEdges) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) { Tcl_SetResult(interp, (char*)"Missing -src", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    cv::Mat dst;
    cv::ximgproc::brightEdges(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::fourierDescriptors -contour mat ?-nbElt int? ?-nbFD int?
TCL_CMD_IMPL(OpencvFourierDescriptors) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-contour")) { Tcl_SetResult(interp, (char*)"Missing -contour", TCL_STATIC); return TCL_ERROR; }
    cv::Mat contour = MatWrapper::GetMatFromObj(interp, args["-contour"]);
    int nbElt = -1, nbFD = -1;
    if (args.count("-nbElt")) Tcl_GetIntFromObj(interp, args["-nbElt"], &nbElt);
    if (args.count("-nbFD")) Tcl_GetIntFromObj(interp, args["-nbFD"], &nbFD);
    cv::Mat dst = cv::ximgproc::fourierDescriptor(contour, nbElt, nbFD);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::runLengthMorphology -src mat -op int -se mat
TCL_CMD_IMPL(OpencvRunLengthMorphology) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src") || !args.count("-op") || !args.count("-se")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    int op;
    Tcl_GetIntFromObj(interp, args["-op"], &op);
    cv::Mat se = MatWrapper::GetMatFromObj(interp, args["-se"]);
    cv::Mat dst;
    cv::ximgproc::runLengthMorphology(src, dst, op, se);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// Handle management for SuperpixelSEEDS objects
static std::unordered_map<std::string, cv::Ptr<cv::ximgproc::SuperpixelSEEDS>> seeds_handles;
static int seeds_counter = 0;

// opencv::createSuperpixelSEEDS -imageWidth int -imageHeight int -imageChannels int -numSuperpixels int -numLevels int ?-prior int? ?-histogramBins int? ?-doubleStep bool?
TCL_CMD_IMPL(OpencvCreateSuperpixelSEEDS) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-imageWidth") || !args.count("-imageHeight") || !args.count("-imageChannels") || !args.count("-numSuperpixels") || !args.count("-numLevels")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    int imageWidth, imageHeight, imageChannels, numSuperpixels, numLevels, prior = 2, histogramBins = 5, doubleStep = 0;
    Tcl_GetIntFromObj(interp, args["-imageWidth"], &imageWidth);
    Tcl_GetIntFromObj(interp, args["-imageHeight"], &imageHeight);
    Tcl_GetIntFromObj(interp, args["-imageChannels"], &imageChannels);
    Tcl_GetIntFromObj(interp, args["-numSuperpixels"], &numSuperpixels);
    Tcl_GetIntFromObj(interp, args["-numLevels"], &numLevels);
    if (args.count("-prior")) Tcl_GetIntFromObj(interp, args["-prior"], &prior);
    if (args.count("-histogramBins")) Tcl_GetIntFromObj(interp, args["-histogramBins"], &histogramBins);
    if (args.count("-doubleStep")) Tcl_GetIntFromObj(interp, args["-doubleStep"], &doubleStep);
    auto seeds = cv::ximgproc::createSuperpixelSEEDS(imageWidth, imageHeight, imageChannels, numSuperpixels, numLevels, prior, histogramBins, doubleStep != 0);
    std::string handle = "seeds_" + std::to_string(++seeds_counter);
    seeds_handles[handle] = seeds;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::superpixelSEEDSIterate -handle string -image mat ?-numIterations int?
TCL_CMD_IMPL(OpencvSuperpixelSEEDSIterate) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-image")) { Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!seeds_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SEEDS handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat image = MatWrapper::GetMatFromObj(interp, args["-image"]);
    int numIterations = 4;
    if (args.count("-numIterations")) Tcl_GetIntFromObj(interp, args["-numIterations"], &numIterations);
    seeds_handles[handle]->iterate(image, numIterations);
    return TCL_OK;
}

// opencv::superpixelSEEDSGetLabels -handle string
TCL_CMD_IMPL(OpencvSuperpixelSEEDSGetLabels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!seeds_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SEEDS handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat labels;
    seeds_handles[handle]->getLabels(labels);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, labels));
    return TCL_OK;
}

// opencv::superpixelSEEDSGetLabelContourMask -handle string ?-thickLine bool?
TCL_CMD_IMPL(OpencvSuperpixelSEEDSGetLabelContourMask) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!seeds_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SEEDS handle", TCL_STATIC); return TCL_ERROR; }
    bool thickLine = true;
    if (args.count("-thickLine")) {
        int val = 1;
        Tcl_GetIntFromObj(interp, args["-thickLine"], &val);
        thickLine = (val != 0);
    }
    cv::Mat mask;
    seeds_handles[handle]->getLabelContourMask(mask, thickLine);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, mask));
    return TCL_OK;
}

// opencv::superpixelSEEDSGetNumberOfSuperpixels -handle string
TCL_CMD_IMPL(OpencvSuperpixelSEEDSGetNumberOfSuperpixels) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!seeds_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SEEDS handle", TCL_STATIC); return TCL_ERROR; }
    int n = seeds_handles[handle]->getNumberOfSuperpixels();
    Tcl_SetObjResult(interp, Tcl_NewIntObj(n));
    return TCL_OK;
}

// opencv::superpixelSEEDSEnforceLabelConnectivity -handle string
TCL_CMD_IMPL(OpencvSuperpixelSEEDSEnforceLabelConnectivity) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!seeds_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SEEDS handle", TCL_STATIC); return TCL_ERROR; }
    seeds_handles[handle]->enforceLabelConnectivity();
    return TCL_OK;
}

// Handle management for EdgeBoxes objects
static std::unordered_map<std::string, cv::Ptr<cv::ximgproc::EdgeBoxes>> edgeboxes_handles;
static int edgeboxes_counter = 0;

// opencv::createEdgeBoxes
TCL_CMD_IMPL(OpencvCreateEdgeBoxes) {
    auto eb = cv::ximgproc::createEdgeBoxes();
    std::string handle = "edgeboxes_" + std::to_string(++edgeboxes_counter);
    edgeboxes_handles[handle] = eb;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::edgeBoxesGetBoundingBoxes -handle string -edgeMap mat -orientationMap mat
TCL_CMD_IMPL(OpencvEdgeBoxesGetBoundingBoxes) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-edgeMap") || !args.count("-orientationMap")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!edgeboxes_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid EdgeBoxes handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat edgeMap = MatWrapper::GetMatFromObj(interp, args["-edgeMap"]);
    cv::Mat orientationMap = MatWrapper::GetMatFromObj(interp, args["-orientationMap"]);
    std::vector<cv::Rect> boxes;
    edgeboxes_handles[handle]->getBoundingBoxes(edgeMap, orientationMap, boxes);
    Tcl_Obj* tclBoxes = Tcl_NewListObj(0, nullptr);
    for (const auto& box : boxes) {
        Tcl_Obj* tclBox = Tcl_NewListObj(0, nullptr);
        Tcl_ListObjAppendElement(interp, tclBox, Tcl_NewIntObj(box.x));
        Tcl_ListObjAppendElement(interp, tclBox, Tcl_NewIntObj(box.y));
        Tcl_ListObjAppendElement(interp, tclBox, Tcl_NewIntObj(box.width));
        Tcl_ListObjAppendElement(interp, tclBox, Tcl_NewIntObj(box.height));
        Tcl_ListObjAppendElement(interp, tclBoxes, tclBox);
    }
    Tcl_SetObjResult(interp, tclBoxes);
    return TCL_OK;
}

// opencv::edgeBoxesSetParams -handle string -param string -value double
TCL_CMD_IMPL(OpencvEdgeBoxesSetParams) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-param") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!edgeboxes_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid EdgeBoxes handle", TCL_STATIC); return TCL_ERROR; }
    std::string param = Tcl_GetString(args["-param"]);
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    auto eb = edgeboxes_handles[handle];
    if (param == "alpha") eb->setAlpha(value);
    else if (param == "beta") eb->setBeta(value);
    else if (param == "eta") eb->setEta(value);
    else if (param == "minScore") eb->setMinScore(value);
    else if (param == "maxBoxes") eb->setMaxBoxes((int)value);
    else if (param == "edgeMinMag") eb->setEdgeMinMag(value);
    else if (param == "edgeMergeThr") eb->setEdgeMergeThr(value);
    else if (param == "clusterMinMag") eb->setClusterMinMag(value);
    else if (param == "maxAspectRatio") eb->setMaxAspectRatio(value);
    else if (param == "minBoxArea") eb->setMinBoxArea(value);
    else if (param == "gamma") eb->setGamma(value);
    else if (param == "kappa") eb->setKappa(value);
    else { Tcl_SetResult(interp, (char*)"Unknown parameter", TCL_STATIC); return TCL_ERROR; }
    return TCL_OK;
}

// opencv::edgeBoxesRelease -handle string
TCL_CMD_IMPL(OpencvEdgeBoxesRelease) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    edgeboxes_handles.erase(handle);
    return TCL_OK;
}

// Handle management for StructuredEdgeDetection objects
static std::unordered_map<std::string, cv::Ptr<cv::ximgproc::StructuredEdgeDetection>> sed_handles;
static int sed_counter = 0;

// opencv::createStructuredEdgeDetection -modelFilename string
TCL_CMD_IMPL(OpencvCreateStructuredEdgeDetection) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-modelFilename")) { Tcl_SetResult(interp, (char*)"Missing -modelFilename", TCL_STATIC); return TCL_ERROR; }
    std::string modelFilename = Tcl_GetString(args["-modelFilename"]);
    auto sed = cv::ximgproc::createStructuredEdgeDetection(modelFilename);
    std::string handle = "sed_" + std::to_string(++sed_counter);
    sed_handles[handle] = sed;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::structuredEdgeDetectionDetectEdges -handle string -src mat
TCL_CMD_IMPL(OpencvStructuredEdgeDetectionDetectEdges) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!sed_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SED handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    cv::Mat dst;
    sed_handles[handle]->detectEdges(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::structuredEdgeDetectionComputeOrientation -handle string -src mat
TCL_CMD_IMPL(OpencvStructuredEdgeDetectionComputeOrientation) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!sed_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SED handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat src = MatWrapper::GetMatFromObj(interp, args["-src"]);
    cv::Mat dst;
    sed_handles[handle]->computeOrientation(src, dst);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::structuredEdgeDetectionEdgesNms -handle string -edgeImage mat -orientationImage mat ?-r int? ?-s int? ?-m float?
TCL_CMD_IMPL(OpencvStructuredEdgeDetectionEdgesNms) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-edgeImage") || !args.count("-orientationImage")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!sed_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid SED handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat edgeImage = MatWrapper::GetMatFromObj(interp, args["-edgeImage"]);
    cv::Mat orientationImage = MatWrapper::GetMatFromObj(interp, args["-orientationImage"]);
    int r = 2, s = 0;
    float m = 1.0f;
    if (args.count("-r")) Tcl_GetIntFromObj(interp, args["-r"], &r);
    if (args.count("-s")) Tcl_GetIntFromObj(interp, args["-s"], &s);
    if (args.count("-m")) {
        double tmp; Tcl_GetDoubleFromObj(interp, args["-m"], &tmp); m = tmp;
    }
    cv::Mat dst;
    sed_handles[handle]->edgesNms(edgeImage, orientationImage, dst, r, s, m);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, dst));
    return TCL_OK;
}

// opencv::structuredEdgeDetectionRelease -handle string
TCL_CMD_IMPL(OpencvStructuredEdgeDetectionRelease) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    sed_handles.erase(handle);
    return TCL_OK;
}

// Handle management for DisparityWLSFilter objects
static std::unordered_map<std::string, cv::Ptr<cv::ximgproc::DisparityWLSFilter>> wls_handles;
static int wls_counter = 0;

// opencv::createDisparityWLSFilter -matcherLeft string
TCL_CMD_IMPL(OpencvCreateDisparityWLSFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-matcherLeft")) { Tcl_SetResult(interp, (char*)"Missing -matcherLeft", TCL_STATIC); return TCL_ERROR; }
    // matcherLeft is a handle to a StereoMatcher object (not managed here)
    // For now, assume matcherLeft is a pointer string (advanced users only)
    void* matcherLeft = nullptr;
    sscanf(Tcl_GetString(args["-matcherLeft"]), "%p", &matcherLeft);
    auto wls = cv::ximgproc::createDisparityWLSFilter((cv::Ptr<cv::StereoMatcher>)(matcherLeft));
    std::string handle = "wls_" + std::to_string(++wls_counter);
    wls_handles[handle] = wls;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::disparityWLSFilterFilter -handle string -left mat -disparityLeft mat -right mat -disparityRight mat
TCL_CMD_IMPL(OpencvDisparityWLSFilterFilter) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-left") || !args.count("-disparityLeft") || !args.count("-right") || !args.count("-disparityRight")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!wls_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid WLS handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat left = MatWrapper::GetMatFromObj(interp, args["-left"]);
    cv::Mat disparityLeft = MatWrapper::GetMatFromObj(interp, args["-disparityLeft"]);
    cv::Mat right = MatWrapper::GetMatFromObj(interp, args["-right"]);
    cv::Mat disparityRight = MatWrapper::GetMatFromObj(interp, args["-disparityRight"]);
    cv::Mat filtered;
    wls_handles[handle]->filter(disparityLeft, left, filtered, disparityRight);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, filtered));
    return TCL_OK;
}

// opencv::disparityWLSFilterSetParams -handle string -param string -value double
TCL_CMD_IMPL(OpencvDisparityWLSFilterSetParams) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle") || !args.count("-param") || !args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing required parameters", TCL_STATIC); return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-handle"]);
    if (!wls_handles.count(handle)) { Tcl_SetResult(interp, (char*)"Invalid WLS handle", TCL_STATIC); return TCL_ERROR; }
    std::string param = Tcl_GetString(args["-param"]);
    double value;
    Tcl_GetDoubleFromObj(interp, args["-value"], &value);
    auto wls = wls_handles[handle];
    if (param == "lambda") wls->setLambda(value);
    else if (param == "sigmaColor") wls->setSigmaColor(value);
    else { Tcl_SetResult(interp, (char*)"Unknown parameter", TCL_STATIC); return TCL_ERROR; }
    return TCL_OK;
}

// opencv::disparityWLSFilterRelease -handle string
TCL_CMD_IMPL(OpencvDisparityWLSFilterRelease) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    wls_handles.erase(handle);
    return TCL_OK;
}

extern "C" DLLEXPORT void RegisterXimgprocCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::ximgprocVersion", OpencvXimgprocVersion_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::niBlackThreshold", OpencvNiBlackThreshold_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::thinning", OpencvThinning_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::anisotropicDiffusion", OpencvAnisotropicDiffusion_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dtFilter", OpencvDtFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::guidedFilter", OpencvGuidedFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::amFilter", OpencvAmFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::jointBilateralFilter", OpencvJointBilateralFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bilateralTextureFilter", OpencvBilateralTextureFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::rollingGuidanceFilter", OpencvRollingGuidanceFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastBilateralSolverFilter", OpencvFastBilateralSolverFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastGlobalSmootherFilter", OpencvFastGlobalSmootherFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::l0Smooth", OpencvL0Smooth_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::weightedMedianFilter", OpencvWeightedMedianFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createSuperpixelSLIC", OpencvCreateSuperpixelSLIC_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSLICIterate", OpencvSuperpixelSLICIterate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSLICGetLabels", OpencvSuperpixelSLICGetLabels_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSLICGetLabelContourMask", OpencvSuperpixelSLICGetLabelContourMask_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSLICGetNumberOfSuperpixels", OpencvSuperpixelSLICGetNumberOfSuperpixels_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSLICEnforceLabelConnectivity", OpencvSuperpixelSLICEnforceLabelConnectivity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createSuperpixelLSC", OpencvCreateSuperpixelLSC_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelLSCIterate", OpencvSuperpixelLSCIterate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelLSCGetLabels", OpencvSuperpixelLSCGetLabels_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelLSCGetLabelContourMask", OpencvSuperpixelLSCGetLabelContourMask_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelLSCGetNumberOfSuperpixels", OpencvSuperpixelLSCGetNumberOfSuperpixels_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelLSCEnforceLabelConnectivity", OpencvSuperpixelLSCEnforceLabelConnectivity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createFastLineDetector", OpencvCreateFastLineDetector_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastLineDetectorDetect", OpencvFastLineDetectorDetect_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastLineDetectorDrawSegments", OpencvFastLineDetectorDrawSegments_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fastLineDetectorRelease", OpencvFastLineDetectorRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ridgeFilter", OpencvRidgeFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::brightEdges", OpencvBrightEdges_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::fourierDescriptors", OpencvFourierDescriptors_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::runLengthMorphology", OpencvRunLengthMorphology_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createSuperpixelSEEDS", OpencvCreateSuperpixelSEEDS_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSEEDSIterate", OpencvSuperpixelSEEDSIterate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSEEDSGetLabels", OpencvSuperpixelSEEDSGetLabels_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSEEDSGetLabelContourMask", OpencvSuperpixelSEEDSGetLabelContourMask_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSEEDSGetNumberOfSuperpixels", OpencvSuperpixelSEEDSGetNumberOfSuperpixels_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::superpixelSEEDSEnforceLabelConnectivity", OpencvSuperpixelSEEDSEnforceLabelConnectivity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createEdgeBoxes", OpencvCreateEdgeBoxes_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::edgeBoxesGetBoundingBoxes", OpencvEdgeBoxesGetBoundingBoxes_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::edgeBoxesSetParams", OpencvEdgeBoxesSetParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::edgeBoxesRelease", OpencvEdgeBoxesRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createStructuredEdgeDetection", OpencvCreateStructuredEdgeDetection_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredEdgeDetectionDetectEdges", OpencvStructuredEdgeDetectionDetectEdges_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredEdgeDetectionComputeOrientation", OpencvStructuredEdgeDetectionComputeOrientation_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredEdgeDetectionEdgesNms", OpencvStructuredEdgeDetectionEdgesNms_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::structuredEdgeDetectionRelease", OpencvStructuredEdgeDetectionRelease_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::createDisparityWLSFilter", OpencvCreateDisparityWLSFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::disparityWLSFilterFilter", OpencvDisparityWLSFilterFilter_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::disparityWLSFilterSetParams", OpencvDisparityWLSFilterSetParams_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::disparityWLSFilterRelease", OpencvDisparityWLSFilterRelease_Cmd, nullptr, nullptr);
} 