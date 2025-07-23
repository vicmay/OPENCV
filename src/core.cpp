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

// opencv::core::matCreate rows cols type
static int MatCreate_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "-rows val -cols val -type val ?-name val?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    int rows=0, cols=0, type=0;
    std::string name;
    if (args.count("-rows")) Tcl_GetIntFromObj(interp, args["-rows"], &rows);
    if (args.count("-cols")) Tcl_GetIntFromObj(interp, args["-cols"], &cols);
    if (args.count("-type")) Tcl_GetIntFromObj(interp, args["-type"], &type);
    if (args.count("-name")) name = Tcl_GetString(args["-name"]);
    auto mat = std::make_shared<cv::Mat>(rows, cols, type);
    std::string handle;
    if (!name.empty()) {
        handle = name;
        opencv_tcl::register_mat_handle(name, mat);
        Tcl_SetResult(interp, (char*)name.c_str(), TCL_VOLATILE);
    } else {
        handle = new_mat_handle(mat);
        Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    }
    return TCL_OK;
}

// opencv::core::matDestroy -mat mat_handle
static int MatDestroy_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    release_mat(Tcl_GetString(args["-mat"]));
    return TCL_OK;
}

// opencv::core::clone -src mat_handle
static int Clone_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(src->clone());
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::zeros -rows val -cols val -type val
static int Zeros_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-rows val -cols val -type val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    int rows, cols, type;
    if (!args.count("-rows") || Tcl_GetIntFromObj(interp, args["-rows"], &rows) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cols") || Tcl_GetIntFromObj(interp, args["-cols"], &cols) != TCL_OK) return TCL_ERROR;
    if (!args.count("-type") || Tcl_GetIntFromObj(interp, args["-type"], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(cv::Mat::zeros(rows, cols, type));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::ones -rows val -cols val -type val
static int Ones_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-rows val -cols val -type val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    int rows, cols, type;
    if (!args.count("-rows") || Tcl_GetIntFromObj(interp, args["-rows"], &rows) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cols") || Tcl_GetIntFromObj(interp, args["-cols"], &cols) != TCL_OK) return TCL_ERROR;
    if (!args.count("-type") || Tcl_GetIntFromObj(interp, args["-type"], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(cv::Mat::ones(rows, cols, type));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::eye -rows val -cols val -type val
static int Eye_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-rows val -cols val -type val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    int rows, cols, type;
    if (!args.count("-rows") || Tcl_GetIntFromObj(interp, args["-rows"], &rows) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cols") || Tcl_GetIntFromObj(interp, args["-cols"], &cols) != TCL_OK) return TCL_ERROR;
    if (!args.count("-type") || Tcl_GetIntFromObj(interp, args["-type"], &type) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>(cv::Mat::eye(rows, cols, type));
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::add -src1 val -src2 val
static int Add_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::add(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::subtract -src1 val -src2 val
static int Subtract_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::subtract(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::multiply -src1 val -src2 val
static int Multiply_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::multiply(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::divide -src1 val -src2 val
static int Divide_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::divide(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::absdiff -src1 val -src2 val
static int Absdiff_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::absdiff(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::bitwiseAnd -src1 val -src2 val
static int BitwiseAnd_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_and(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::bitwiseOr -src1 val -src2 val
static int BitwiseOr_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_or(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::bitwiseXor -src1 val -src2 val
static int BitwiseXor_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_xor(*src1, *src2, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::bitwiseNot -src val
static int BitwiseNot_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::bitwise_not(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::minMaxLoc -src val
static int MinMaxLoc_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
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

// opencv::core::transpose -src val
static int Transpose_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::transpose(*src, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::flip -src val -flipCode val
static int Flip_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src val -flipCode val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-flipCode")) {
        Tcl_SetResult(interp, (char*)"Missing -flipCode argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    if (!src) return TCL_ERROR;
    int flipCode;
    if (Tcl_GetIntFromObj(interp, args["-flipCode"], &flipCode) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::flip(*src, *mat, flipCode);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// opencv::core::copyTo -src val
static int CopyTo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    if (!src) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    src->copyTo(*mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}

// Scalar add: opencv::core::addScalar -mat mat_handle -scalar scalar_list
static int AddScalar_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle -scalar scalar_list");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-scalar")) {
        Tcl_SetResult(interp, (char*)"Missing -scalar argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-mat"]));
    if (!src) return TCL_ERROR;
    cv::Scalar s = OpenCVUtils::GetScalarFromList(interp, args["-scalar"]);
    auto mat = std::make_shared<cv::Mat>();
    cv::add(*src, s, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// Scalar multiply: opencv::core::multiplyScalar -mat mat_handle -scalar scalar
static int MultiplyScalar_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle -scalar scalar");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-scalar")) {
        Tcl_SetResult(interp, (char*)"Missing -scalar argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-mat"]));
    if (!src) return TCL_ERROR;
    double s;
    if (Tcl_GetDoubleFromObj(interp, args["-scalar"], &s) != TCL_OK) return TCL_ERROR;
    auto mat = std::make_shared<cv::Mat>();
    cv::multiply(*src, s, *mat);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// Dot product: opencv::core::dot -mat1 mat_handle -mat2 mat_handle
static int Dot_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat1 mat_handle -mat2 mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat1")) {
        Tcl_SetResult(interp, (char*)"Missing -mat1 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-mat2")) {
        Tcl_SetResult(interp, (char*)"Missing -mat2 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m1 = get_mat(Tcl_GetString(args["-mat1"]));
    auto m2 = get_mat(Tcl_GetString(args["-mat2"]));
    if (!m1 || !m2) return TCL_ERROR;
    double result = m1->dot(*m2);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
// Norm: opencv::core::norm -mat mat_handle
static int Norm_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    double result = cv::norm(*m);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(result));
    return TCL_OK;
}
// Sum: opencv::core::sum -mat mat_handle
static int Sum_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    cv::Scalar s = cv::sum(*m);
    Tcl_SetObjResult(interp, OpenCVUtils::CreateScalarList(interp, s));
    return TCL_OK;
}
// Mean: opencv::core::mean -mat mat_handle
static int Mean_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    cv::Scalar s = cv::mean(*m);
    Tcl_SetObjResult(interp, OpenCVUtils::CreateScalarList(interp, s));
    return TCL_OK;
}
// MeanStdDev: opencv::core::meanStdDev -mat mat_handle
static int MeanStdDev_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    cv::Scalar mean, stddev;
    cv::meanStdDev(*m, mean, stddev);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, OpenCVUtils::CreateScalarList(interp, mean));
    Tcl_ListObjAppendElement(interp, result, OpenCVUtils::CreateScalarList(interp, stddev));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// CountNonZero: opencv::core::countNonZero -mat mat_handle
static int CountNonZero_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    int count = cv::countNonZero(*m);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(count));
    return TCL_OK;
}

// convertTo: opencv::core::convertTo -src type ?alpha? ?beta?
static int ConvertTo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3 || objc > 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src type ?alpha? ?beta?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    if (!src) return TCL_ERROR;
    int rtype;
    if (!args.count("-type") || Tcl_GetIntFromObj(interp, args["-type"], &rtype) != TCL_OK) return TCL_ERROR;
    double alpha = 1.0, beta = 0.0;
    if (args.count("-alpha")) Tcl_GetDoubleFromObj(interp, args["-alpha"], &alpha);
    if (args.count("-beta")) Tcl_GetDoubleFromObj(interp, args["-beta"], &beta);
    auto mat = std::make_shared<cv::Mat>();
    src->convertTo(*mat, rtype, alpha, beta);
    auto handle = new_mat_handle(mat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// setTo: opencv::core::setTo -mat scalar_list
static int SetTo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat scalar_list");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    if (!mat) return TCL_ERROR;
    cv::Scalar s = OpenCVUtils::GetScalarFromList(interp, args["-scalar"]);
    mat->setTo(s);
    return TCL_OK;
}
// setIdentity: opencv::core::setIdentity -mat
static int SetIdentity_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    if (!mat) return TCL_ERROR;
    cv::setIdentity(*mat);
    return TCL_OK;
}
// reshape: opencv::core::reshape -mat cn rows
static int Reshape_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat cn rows");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    if (!mat) return TCL_ERROR;
    int cn, rows;
    if (!args.count("-cn") || Tcl_GetIntFromObj(interp, args["-cn"], &cn) != TCL_OK) return TCL_ERROR;
    if (!args.count("-rows") || Tcl_GetIntFromObj(interp, args["-rows"], &rows) != TCL_OK) return TCL_ERROR;
    auto reshaped = std::make_shared<cv::Mat>(mat->reshape(cn, rows));
    auto handle = new_mat_handle(reshaped);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// ROI: opencv::core::roi -mat x y w h
static int Roi_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat x y w h");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto mat = get_mat(Tcl_GetString(args["-mat"]));
    if (!mat) return TCL_ERROR;
    int x, y, w, h;
    if (!args.count("-x") || Tcl_GetIntFromObj(interp, args["-x"], &x) != TCL_OK) return TCL_ERROR;
    if (!args.count("-y") || Tcl_GetIntFromObj(interp, args["-y"], &y) != TCL_OK) return TCL_ERROR;
    if (!args.count("-w") || Tcl_GetIntFromObj(interp, args["-w"], &w) != TCL_OK) return TCL_ERROR;
    if (!args.count("-h") || Tcl_GetIntFromObj(interp, args["-h"], &h) != TCL_OK) return TCL_ERROR;
    cv::Rect roi(x, y, w, h);
    auto submat = std::make_shared<cv::Mat>((*mat)(roi));
    auto handle = new_mat_handle(submat);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// compare: opencv::core::compare -src1 val -src2 val -cmpop val
static int Compare_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src1 val -src2 val -cmpop val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src1")) {
        Tcl_SetResult(interp, (char*)"Missing -src1 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-src2")) {
        Tcl_SetResult(interp, (char*)"Missing -src2 argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-cmpop")) {
        Tcl_SetResult(interp, (char*)"Missing -cmpop argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src1 = get_mat(Tcl_GetString(args["-src1"]));
    auto src2 = get_mat(Tcl_GetString(args["-src2"]));
    if (!src1 || !src2) return TCL_ERROR;
    int cmpop;
    if (Tcl_GetIntFromObj(interp, args["-cmpop"], &cmpop) != TCL_OK) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>();
    cv::compare(*src1, *src2, *dst, cmpop);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// inRange: opencv::core::inRange -src lowerb upperb
static int InRange_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "-src lowerb upperb");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-src")) {
        Tcl_SetResult(interp, (char*)"Missing -src argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-lowerb")) {
        Tcl_SetResult(interp, (char*)"Missing -lowerb argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-upperb")) {
        Tcl_SetResult(interp, (char*)"Missing -upperb argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto src = get_mat(Tcl_GetString(args["-src"]));
    if (!src) return TCL_ERROR;
    cv::Scalar lowerb = OpenCVUtils::GetScalarFromList(interp, args["-lowerb"]);
    cv::Scalar upperb = OpenCVUtils::GetScalarFromList(interp, args["-upperb"]);
    auto dst = std::make_shared<cv::Mat>();
    cv::inRange(*src, lowerb, upperb, *dst);
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// hconcat: opencv::core::hconcat -list list_of_mat_handles
static int HConcat_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-list list_of_mat_handles");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-list")) {
        Tcl_SetResult(interp, (char*)"Missing -list argument", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, args["-list"], &listLen, &listElems) != TCL_OK || listLen < 1) return TCL_ERROR;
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
// vconcat: opencv::core::vconcat -list list_of_mat_handles
static int VConcat_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-list list_of_mat_handles");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-list")) {
        Tcl_SetResult(interp, (char*)"Missing -list argument", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, args["-list"], &listLen, &listElems) != TCL_OK || listLen < 1) return TCL_ERROR;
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
// Matrix info: opencv::core::matInfo -mat mat_handle
static int MatInfo_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat mat_handle");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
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
// Matrix element access: opencv::core::matAt -mat row col channel
static int MatAt_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat row col channel");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    int row, col, ch;
    if (!args.count("-row") || Tcl_GetIntFromObj(interp, args["-row"], &row) != TCL_OK) return TCL_ERROR;
    if (!args.count("-col") || Tcl_GetIntFromObj(interp, args["-col"], &col) != TCL_OK) return TCL_ERROR;
    if (!args.count("-channel") || Tcl_GetIntFromObj(interp, args["-channel"], &ch) != TCL_OK) return TCL_ERROR;
    double val = m->at<cv::Vec3d>(row, col)[ch];
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(val));
    return TCL_OK;
}
// repeat: opencv::core::repeat -mat ny nx
static int Repeat_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat ny nx");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    int ny, nx;
    if (!args.count("-ny") || Tcl_GetIntFromObj(interp, args["-ny"], &ny) != TCL_OK) return TCL_ERROR;
    if (!args.count("-nx") || Tcl_GetIntFromObj(interp, args["-nx"], &nx) != TCL_OK) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>(cv::repeat(*m, ny, nx));
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// range: opencv::core::range -start val -end val
static int Range_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "-start val -end val");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-start")) {
        Tcl_SetResult(interp, (char*)"Missing -start argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-end")) {
        Tcl_SetResult(interp, (char*)"Missing -end argument", TCL_STATIC);
        return TCL_ERROR;
    }
    int start, end;
    if (Tcl_GetIntFromObj(interp, args["-start"], &start) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-end"], &end) != TCL_OK) return TCL_ERROR;
    cv::Range r(start, end);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(r.start));
    Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(r.end));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// diag: opencv::core::diag -mat
static int Diag_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    auto dst = std::make_shared<cv::Mat>(cv::Mat::diag(*m));
    auto handle = new_mat_handle(dst);
    Tcl_SetResult(interp, (char*)handle.c_str(), TCL_VOLATILE);
    return TCL_OK;
}
// trace: opencv::core::trace -mat
static int Trace_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    cv::Scalar s = cv::trace(*m);
    Tcl_SetObjResult(interp, OpenCVUtils::CreateScalarList(interp, s));
    return TCL_OK;
}

// Matrix element setter: opencv::core::matSet -mat mat_handle -row row -col col -value value ?-channel ch?
static int MatSet_Cmd(ClientData, Tcl_Interp* interp, int objc, Tcl_Obj* const objv[]) {
    if (objc < 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "-mat val -row val -col val -value val ?-channel val?");
        return TCL_ERROR;
    }
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-mat")) {
        Tcl_SetResult(interp, (char*)"Missing -mat argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-row")) {
        Tcl_SetResult(interp, (char*)"Missing -row argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-col")) {
        Tcl_SetResult(interp, (char*)"Missing -col argument", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-value")) {
        Tcl_SetResult(interp, (char*)"Missing -value argument", TCL_STATIC);
        return TCL_ERROR;
    }
    auto m = get_mat(Tcl_GetString(args["-mat"]));
    if (!m) return TCL_ERROR;
    int row, col, ch = 0;
    if (Tcl_GetIntFromObj(interp, args["-row"], &row) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-col"], &col) != TCL_OK) return TCL_ERROR;
    double value;
    if (Tcl_GetDoubleFromObj(interp, args["-value"], &value) != TCL_OK) return TCL_ERROR;
    int channels = m->channels();
    if (channels > 1) {
        if (!args.count("-channel")) {
            Tcl_SetResult(interp, (char*)"Missing -channel argument for multi-channel Mat", TCL_STATIC);
            return TCL_ERROR;
        }
        if (Tcl_GetIntFromObj(interp, args["-channel"], &ch) != TCL_OK) return TCL_ERROR;
        if (ch < 0 || ch >= channels) {
            Tcl_SetResult(interp, (char*)"Channel index out of range", TCL_STATIC);
            return TCL_ERROR;
        }
    }
    if (row < 0 || row >= m->rows || col < 0 || col >= m->cols) {
        Tcl_SetResult(interp, (char*)"Row or column index out of range", TCL_STATIC);
        return TCL_ERROR;
    }
    int type = m->type();
    int depth = CV_MAT_DEPTH(type);
    // Set value based on depth and channels
    if (channels == 1) {
        switch (depth) {
            case CV_8U:  m->at<uchar>(row, col) = static_cast<uchar>(value); break;
            case CV_8S:  m->at<schar>(row, col) = static_cast<schar>(value); break;
            case CV_16U: m->at<ushort>(row, col) = static_cast<ushort>(value); break;
            case CV_16S: m->at<short>(row, col) = static_cast<short>(value); break;
            case CV_32S: m->at<int>(row, col) = static_cast<int>(value); break;
            case CV_32F: m->at<float>(row, col) = static_cast<float>(value); break;
            case CV_64F: m->at<double>(row, col) = value; break;
            default:
                Tcl_SetResult(interp, (char*)"Unsupported Mat depth", TCL_STATIC);
                return TCL_ERROR;
        }
    } else {
        switch (depth) {
            case CV_8U:  m->at<cv::Vec<uchar, 4>>(row, col)[ch] = static_cast<uchar>(value); break;
            case CV_8S:  m->at<cv::Vec<schar, 4>>(row, col)[ch] = static_cast<schar>(value); break;
            case CV_16U: m->at<cv::Vec<ushort, 4>>(row, col)[ch] = static_cast<ushort>(value); break;
            case CV_16S: m->at<cv::Vec<short, 4>>(row, col)[ch] = static_cast<short>(value); break;
            case CV_32S: m->at<cv::Vec<int, 4>>(row, col)[ch] = static_cast<int>(value); break;
            case CV_32F: m->at<cv::Vec<float, 4>>(row, col)[ch] = static_cast<float>(value); break;
            case CV_64F: m->at<cv::Vec<double, 4>>(row, col)[ch] = value; break;
            default:
                Tcl_SetResult(interp, (char*)"Unsupported Mat depth", TCL_STATIC);
                return TCL_ERROR;
        }
    }
    return TCL_OK;
}

// Registration
void RegisterCoreCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::core::matCreate", MatCreate_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::matDestroy", MatDestroy_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::clone", Clone_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::zeros", Zeros_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::ones", Ones_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::eye", Eye_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::add", Add_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::subtract", Subtract_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::multiply", Multiply_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::divide", Divide_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::absdiff", Absdiff_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::bitwiseAnd", BitwiseAnd_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::bitwiseOr", BitwiseOr_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::bitwiseXor", BitwiseXor_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::bitwiseNot", BitwiseNot_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::minMaxLoc", MinMaxLoc_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::transpose", Transpose_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::flip", Flip_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::copyTo", CopyTo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::addScalar", AddScalar_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::multiplyScalar", MultiplyScalar_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::dot", Dot_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::norm", Norm_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::sum", Sum_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::mean", Mean_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::meanStdDev", MeanStdDev_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::countNonZero", CountNonZero_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::convertTo", ConvertTo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::setTo", SetTo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::setIdentity", SetIdentity_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::reshape", Reshape_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::roi", Roi_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::compare", Compare_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::inRange", InRange_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::hconcat", HConcat_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::vconcat", VConcat_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::matInfo", MatInfo_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::matAt", MatAt_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::repeat", Repeat_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::range", Range_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::diag", Diag_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::trace", Trace_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::core::matSet", MatSet_Cmd, nullptr, nullptr);

    // Register OpenCV constants in the opencv namespace
    Tcl_Eval(interp, "namespace eval opencv {} ");
    // Color space conversion constants
    Tcl_SetVar(interp, "opencv::COLOR_BGR2GRAY", "6", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::COLOR_RGB2GRAY", "7", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::COLOR_BGR2HSV", "40", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::COLOR_HSV2BGR", "54", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::COLOR_BGR2RGB", "4", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::COLOR_RGB2BGR", "4", TCL_GLOBAL_ONLY);
    // Threshold types
    Tcl_SetVar(interp, "opencv::THRESH_BINARY", "0", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::THRESH_BINARY_INV", "1", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::THRESH_TRUNC", "2", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::THRESH_TOZERO", "3", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::THRESH_TOZERO_INV", "4", TCL_GLOBAL_ONLY);
    // Interpolation methods
    Tcl_SetVar(interp, "opencv::INTER_NEAREST", "0", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::INTER_LINEAR", "1", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::INTER_CUBIC", "2", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::INTER_AREA", "3", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::INTER_LANCZOS4", "4", TCL_GLOBAL_ONLY);
    // Flip codes
    Tcl_SetVar(interp, "opencv::FLIP_HORIZONTAL", "1", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::FLIP_VERTICAL", "0", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::FLIP_BOTH", "-1", TCL_GLOBAL_ONLY);
    // Video codecs
    Tcl_SetVar(interp, "opencv::FOURCC_MJPG", "1196444237", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::FOURCC_MP4V", "1983148141", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::FOURCC_XVID", "1145656920", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::FOURCC_H264", "875967048", TCL_GLOBAL_ONLY);
    // Matrix types
    Tcl_SetVar(interp, "opencv::CV_8UC1", "0", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_8UC2", "8", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_8UC3", "16", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_8UC4", "24", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_8SC1", "1", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_8SC2", "9", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_8SC3", "17", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_8SC4", "25", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16UC1", "2", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16UC2", "10", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16UC3", "18", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16UC4", "26", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16SC1", "3", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16SC2", "11", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16SC3", "19", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_16SC4", "27", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32SC1", "4", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32SC2", "12", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32SC3", "20", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32SC4", "28", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32FC1", "5", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32FC2", "13", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32FC3", "21", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_32FC4", "29", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_64FC1", "6", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_64FC2", "14", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_64FC3", "22", TCL_GLOBAL_ONLY);
    Tcl_SetVar(interp, "opencv::CV_64FC4", "30", TCL_GLOBAL_ONLY);
} 