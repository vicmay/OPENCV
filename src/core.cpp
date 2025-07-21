#include <tcl.h>
#include <opencv2/opencv.hpp>
#include "handles.h"
#include <vector>
#include <string>
#include "opencv_tcl.h"

using namespace opencv_tcl;

// Helper: parse int list to cv::Size
static cv::Size parse_size(Tcl_Interp* interp, Tcl_Obj* obj) {
    int len;
    Tcl_Obj** elems;
    if (Tcl_ListObjGetElements(interp, obj, &len, &elems) != TCL_OK || len != 2) return cv::Size();
    int w, h;
    Tcl_GetIntFromObj(interp, elems[0], &h);
    Tcl_GetIntFromObj(interp, elems[1], &w);
    return cv::Size(w, h);
}

// opencv::matCreate rows cols type
static int MatCreate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4 && objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "rows cols type ?name?");
        return TCL_ERROR;
    }
    int rows, cols, type;
    if (Tcl_GetIntFromObj(interp, objv[1], &rows) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[2], &cols) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(rows, cols, type);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::matDestroy mat_handle
static int MatDestroy_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    release_mat(Tcl_GetString(objv[1]));
    return TCL_OK;
}

// opencv::clone mat_handle
static int Clone_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(src->clone());
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::zeros rows cols type
static int Zeros_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "rows cols type");
        return TCL_ERROR;
    }
    int rows, cols, type;
    if (Tcl_GetIntFromObj(interp, objv[1], &rows) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[2], &cols) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(cv::Mat::zeros(rows, cols, type));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::ones rows cols type
static int Ones_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "rows cols type");
        return TCL_ERROR;
    }
    int rows, cols, type;
    if (Tcl_GetIntFromObj(interp, objv[1], &rows) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[2], &cols) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(cv::Mat::ones(rows, cols, type));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::eye rows cols type
static int Eye_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "rows cols type");
        return TCL_ERROR;
    }
    int rows, cols, type;
    if (Tcl_GetIntFromObj(interp, objv[1], &rows) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[2], &cols) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(cv::Mat::eye(rows, cols, type));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::add src1 src2
static int Add_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::add(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::subtract src1 src2
static int Subtract_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::subtract(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::multiply src1 src2
static int Multiply_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::multiply(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::divide src1 src2
static int Divide_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::divide(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::absdiff src1 src2
static int Absdiff_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::absdiff(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::bitwiseAnd src1 src2
static int BitwiseAnd_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_and(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::bitwiseOr src1 src2
static int BitwiseOr_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_or(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::bitwiseXor src1 src2
static int BitwiseXor_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_xor(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::bitwiseNot src
static int BitwiseNot_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "src");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_not(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::minMaxLoc src
static int MinMaxLoc_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "src");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    double minVal, maxVal;
    cv::Point minLoc, maxLoc;
    cv::minMaxLoc(*src, &minVal, &maxVal, &minLoc, &maxLoc);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(minVal));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewDoubleObj(maxVal));
    Tcl_Obj* minLocList = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, minLocList, Tcl_NewIntObj(minLoc.x));
    Tcl_ListObjAppendElement(interp, minLocList, Tcl_NewIntObj(minLoc.y));
    Tcl_Obj* maxLocList = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, maxLocList, Tcl_NewIntObj(maxLoc.x));
    Tcl_ListObjAppendElement(interp, maxLocList, Tcl_NewIntObj(maxLoc.y));
    Tcl_ListObjAppendElement(interp, result, minLocList);
    Tcl_ListObjAppendElement(interp, result, maxLocList);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::transpose src
static int Transpose_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "src");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::transpose(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::flip src flipCode
static int Flip_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "src flipCode");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    int flipCode;
    if (Tcl_GetIntFromObj(interp, objv[2], &flipCode) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::flip(*src, *mat, flipCode);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::copyTo src
static int CopyTo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "src");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    src->copyTo(*mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// Scalar add: opencv::addScalar mat_handle scalar_list
static int AddScalar_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle scalar_list");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    cv::Scalar s = OpenCVUtils::GetScalarFromList(interp, objv[2]);
    auto mat = std::make_shared<cv::Mat>();
    cv::add(*src, s, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// Scalar multiply: opencv::multiplyScalar mat_handle scalar
static int MultiplyScalar_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle scalar");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    double s;
    if (Tcl_GetDoubleFromObj(interp, objv[2], &s) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::multiply(*src, s, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// Dot product: opencv::dot mat1 mat2
static int Dot_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat1 mat2");
        return TCL_ERROR;
    }
    auto m1 = get_mat(Tcl_GetString(objv[1]));
    auto m2 = get_mat(Tcl_GetString(objv[2]));
    if (!m1 || !m2) return TCL_ERROR;
    double result = m1->dot(*m2);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
// Norm: opencv::norm mat_handle
static int Norm_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    double result = cv::norm(*m);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
// Sum: opencv::sum mat_handle
static int Sum_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    cv::Scalar s = cv::sum(*m);
    Tcl_SetObjResult(interp, OpenCVUtils::CreateScalarList(interp, s));
    return TCL_OK;
}
// Mean: opencv::mean mat_handle
static int Mean_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    cv::Scalar s = cv::mean(*m);
    Tcl_SetObjResult(interp, OpenCVUtils::CreateScalarList(interp, s));
    return TCL_OK;
}
// MeanStdDev: opencv::meanStdDev mat_handle
static int MeanStdDev_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    cv::Scalar mean, stddev;
    cv::meanStdDev(*m, mean, stddev);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, OpenCVUtils::CreateScalarList(interp, mean));
    Tcl_ListObjAppendElement(interp, result, OpenCVUtils::CreateScalarList(interp, stddev));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// CountNonZero: opencv::countNonZero mat_handle
static int CountNonZero_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    int count = cv::countNonZero(*m);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(count));
    return TCL_OK;
}

// convertTo: opencv::convertTo src type ?alpha? ?beta?
static int ConvertTo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "src type ?alpha? ?beta?");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    int rtype;
    if (Tcl_GetIntFromObj(interp, objv[2], &rtype) != TCL_OK) return TCL_ERROR;
    double alpha = 1.0, beta = 0.0;
    if (objc > 3) Tcl_GetDoubleFromObj(interp, objv[3], &alpha);
    if (objc > 4) Tcl_GetDoubleFromObj(interp, objv[4], &beta);
    auto mat = std::make_shared<cv::Mat>();
    src->convertTo(*mat, rtype, alpha, beta);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// setTo: opencv::setTo mat_handle scalar_list
static int SetTo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle scalar_list");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    if (!mat) return TCL_ERROR;
    cv::Scalar s = OpenCVUtils::GetScalarFromList(interp, objv[2]);
    mat->setTo(s);
    return TCL_OK;
}
// setIdentity: opencv::setIdentity mat_handle
static int SetIdentity_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    if (!mat) return TCL_ERROR;
    cv::setIdentity(*mat);
    return TCL_OK;
}
// reshape: opencv::reshape mat_handle cn rows
static int Reshape_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle cn rows");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    if (!mat) return TCL_ERROR;
    int cn, rows;
    if (Tcl_GetIntFromObj(interp, objv[2], &cn) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &rows) != TCL_OK) return TCL_ERROR;
    auto reshaped = std::make_shared<cv::Mat>(mat->reshape(cn, rows));
    auto handle = new_mat_handle(reshaped);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// ROI: opencv::roi mat_handle x y w h
static int Roi_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle x y w h");
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(objv[1]));
    if (!mat) return TCL_ERROR;
    int x, y, w, h;
    if (Tcl_GetIntFromObj(interp, objv[2], &x) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &y) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &w) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[5], &h) != TCL_OK) return TCL_ERROR;
    cv::Rect roi(x, y, w, h);
    auto submat = std::make_shared<cv::Mat>((*mat)(roi));
    auto handle = new_mat_handle(submat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// compare: opencv::compare src1 src2 cmpop
static int Compare_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src1 src2 cmpop");
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(objv[1]));
    auto src2 = get_mat(Tcl_GetString(objv[2]));
    if (!src1 || !src2) return TCL_ERROR;
    int cmpop;
    if (Tcl_GetIntFromObj(interp, objv[3], &cmpop) != TCL_OK) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>();
    cv::compare(*src1, *src2, *dst, cmpop);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// inRange: opencv::inRange src lowerb upperb
static int InRange_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "src lowerb upperb");
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(objv[1]));
    if (!src) return TCL_ERROR;
    cv::Scalar lowerb = OpenCVUtils::GetScalarFromList(interp, objv[2]);
    cv::Scalar upperb = OpenCVUtils::GetScalarFromList(interp, objv[3]);
    auto dst = std::make_shared<cv::Mat>();
    cv::inRange(*src, lowerb, upperb, *dst);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// hconcat: opencv::hconcat list_of_mat_handles
static int HConcat_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "list_of_mat_handles");
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 1) return TCL_ERROR;
    std::vector<cv::Mat> mats;
    for (int i = 0; i < listLen; ++i) {
        auto m = get_mat(Tcl_GetString(listElems[i]));
        if (!m) return TCL_ERROR;
        mats.push_back(*m);
    }
    auto dst = std::make_shared<cv::Mat>();
    cv::hconcat(mats, *dst);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// vconcat: opencv::vconcat list_of_mat_handles
static int VConcat_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "list_of_mat_handles");
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 1) return TCL_ERROR;
    std::vector<cv::Mat> mats;
    for (int i = 0; i < listLen; ++i) {
        auto m = get_mat(Tcl_GetString(listElems[i]));
        if (!m) return TCL_ERROR;
        mats.push_back(*m);
    }
    auto dst = std::make_shared<cv::Mat>();
    cv::vconcat(mats, *dst);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// Matrix info: opencv::matInfo mat_handle
static int MatInfo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(m->rows));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(m->cols));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(m->type()));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(m->channels()));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(m->depth()));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewBooleanObj(m->isContinuous()));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// Matrix element access: opencv::matAt mat_handle row col channel
static int MatAt_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle row col channel");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    int row, col, ch;
    if (Tcl_GetIntFromObj(interp, objv[2], &row) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &col) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[4], &ch) != TCL_OK) return TCL_ERROR;
    double val = m->at<cv::Vec3d>(row, col)[ch];
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(val));
    return TCL_OK;
}
// repeat: opencv::repeat mat_handle ny nx
static int Repeat_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle ny nx");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    int ny, nx;
    if (Tcl_GetIntFromObj(interp, objv[2], &ny) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[3], &nx) != TCL_OK) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>(cv::repeat(*m, ny, nx));
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// range: opencv::range start end
static int Range_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "start end");
        return TCL_ERROR;
    }
    int start, end;
    if (Tcl_GetIntFromObj(interp, objv[1], &start) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[2], &end) != TCL_OK) return TCL_ERROR;
    cv::Range r(start, end);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(r.start));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(r.end));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// diag: opencv::diag mat_handle
static int Diag_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>(cv::Mat::diag(*m));
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// trace: opencv::trace mat_handle
static int Trace_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_handle");
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(objv[1]));
    if (!m) return TCL_ERROR;
    cv::Scalar s = cv::trace(*m);
    Tcl_SetObjResult(interp, OpenCVUtils::CreateScalarList(interp, s));
    return TCL_OK;
}

// Registration
void RegisterCoreCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::matCreate", MatCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::matDestroy", MatDestroy_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::clone", Clone_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::zeros", Zeros_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::ones", Ones_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::eye", Eye_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::add", Add_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::subtract", Subtract_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::multiply", Multiply_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::divide", Divide_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::absdiff", Absdiff_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bitwiseAnd", BitwiseAnd_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bitwiseOr", BitwiseOr_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bitwiseXor", BitwiseXor_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::bitwiseNot", BitwiseNot_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::minMaxLoc", MinMaxLoc_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::transpose", Transpose_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::flip", Flip_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::copyTo", CopyTo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::addScalar", AddScalar_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::multiplyScalar", MultiplyScalar_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dot", Dot_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::norm", Norm_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::sum", Sum_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::mean", Mean_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::meanStdDev", MeanStdDev_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::countNonZero", CountNonZero_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::convertTo", ConvertTo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::setTo", SetTo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::setIdentity", SetIdentity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::reshape", Reshape_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::roi", Roi_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::compare", Compare_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::inRange", InRange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::hconcat", HConcat_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::vconcat", VConcat_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::matInfo", MatInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::matAt", MatAt_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::repeat", Repeat_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::range", Range_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::diag", Diag_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::trace", Trace_Cmd, nullptr, nullptr);
} 