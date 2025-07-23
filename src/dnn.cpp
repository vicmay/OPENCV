#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/dnn.hpp>
#include <unordered_map>
#include <string>
#include <vector>

// Handle management for dnn::Net objects
static std::unordered_map<std::string, cv::dnn::Net> net_handles;
static int net_counter = 0;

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

// opencv::dnnReadNet modelPath [configPath] [framework]
TCL_CMD_IMPL(OpencvDnnReadNet) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-model")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -model", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string model = Tcl_GetString(args["-model"]);
    std::string config = (args.count("-config")) ? Tcl_GetString(args["-config"]) : "";
    std::string framework = (args.count("-framework")) ? Tcl_GetString(args["-framework"]) : "";
    cv::dnn::Net net = cv::dnn::readNet(model, config, framework);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::dnnSetInput net_handle blob
TCL_CMD_IMPL(OpencvDnnSetInput) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-blob")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -blob", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid net handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat blob = MatWrapper::GetMatFromObj(interp, args["-blob"]);
    it->second.setInput(blob);
    return TCL_OK;
}

// opencv::dnnForward net_handle [outputName]
TCL_CMD_IMPL(OpencvDnnForward) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid net handle", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat out;
    if (args.count("-outputName")) {
        std::string outName = Tcl_GetString(args["-outputName"]);
        out = it->second.forward(outName);
    } else {
        out = it->second.forward();
    }
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// opencv::dnnGetLayerNames net_handle
TCL_CMD_IMPL(OpencvDnnGetLayerNames) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid net handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<std::string> names = it->second.getLayerNames();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& n : names) Tcl_ListObjAppendElement(interp, result, Tcl_NewStringObj(n.c_str(), -1));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::dnnGetUnconnectedOutLayers net_handle
TCL_CMD_IMPL(OpencvDnnGetUnconnectedOutLayers) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) {
        Tcl_SetResult(interp, (char*)"Invalid net handle", TCL_STATIC);
        return TCL_ERROR;
    }
    std::vector<int> idxs = it->second.getUnconnectedOutLayers();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (int i : idxs) Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(i));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::dnnSetPreferableBackend net_handle backendId
TCL_CMD_IMPL(OpencvDnnSetPreferableBackend) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-backendId")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -backendId", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    int backend;
    if (Tcl_GetIntFromObj(interp, args["-backendId"], &backend) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setPreferableBackend(backend);
    return TCL_OK;
}

// opencv::dnnSetPreferableTarget net_handle targetId
TCL_CMD_IMPL(OpencvDnnSetPreferableTarget) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-targetId")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -targetId", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    int target;
    if (Tcl_GetIntFromObj(interp, args["-targetId"], &target) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setPreferableTarget(target);
    return TCL_OK;
}

// opencv::dnnBlobFromImage image scalefactor size mean swapRB crop
TCL_CMD_IMPL(OpencvDnnBlobFromImage) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-image")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -image", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-scalefactor")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -scalefactor", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-size")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -size", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-mean")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -mean", TCL_STATIC);
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, args["-image"]);
    double scalefactor; if (Tcl_GetDoubleFromObj(interp, args["-scalefactor"], &scalefactor) != TCL_OK) return TCL_ERROR;
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, args["-size"], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    int meanlen; Tcl_Obj** meanlist;
    if (Tcl_ListObjGetElements(interp, args["-mean"], &meanlen, &meanlist) != TCL_OK || meanlen != 3) return TCL_ERROR;
    double m0, m1, m2;
    Tcl_GetDoubleFromObj(interp, meanlist[0], &m0);
    Tcl_GetDoubleFromObj(interp, meanlist[1], &m1);
    Tcl_GetDoubleFromObj(interp, meanlist[2], &m2);
    int swapRB, crop;
    if (Tcl_GetIntFromObj(interp, args["-swapRB"], &swapRB) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-crop"], &crop) != TCL_OK) return TCL_ERROR;
    cv::Mat blob = cv::dnn::blobFromImage(img, scalefactor, cv::Size(w, h), cv::Scalar(m0, m1, m2), swapRB, crop);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, blob));
    return TCL_OK;
}

// opencv::dnnBlobFromImages imageList scalefactor size mean swapRB crop
TCL_CMD_IMPL(OpencvDnnBlobFromImages) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-imageList")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -imageList", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-scalefactor")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -scalefactor", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-size")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -size", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-mean")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -mean", TCL_STATIC);
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, args["-imageList"], &listLen, &listElems) != TCL_OK || listLen < 1) return TCL_ERROR;
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) return TCL_ERROR;
        images.push_back(img);
    }
    double scalefactor; if (Tcl_GetDoubleFromObj(interp, args["-scalefactor"], &scalefactor) != TCL_OK) return TCL_ERROR;
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, args["-size"], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    int meanlen; Tcl_Obj** meanlist;
    if (Tcl_ListObjGetElements(interp, args["-mean"], &meanlen, &meanlist) != TCL_OK || meanlen != 3) return TCL_ERROR;
    double m0, m1, m2;
    Tcl_GetDoubleFromObj(interp, meanlist[0], &m0);
    Tcl_GetDoubleFromObj(interp, meanlist[1], &m1);
    Tcl_GetDoubleFromObj(interp, meanlist[2], &m2);
    int swapRB, crop;
    if (Tcl_GetIntFromObj(interp, args["-swapRB"], &swapRB) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, args["-crop"], &crop) != TCL_OK) return TCL_ERROR;
    cv::Mat blob = cv::dnn::blobFromImages(images, scalefactor, cv::Size(w, h), cv::Scalar(m0, m1, m2), swapRB, crop);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, blob));
    return TCL_OK;
}

// opencv::dnnReadNetFromCaffe prototxt [caffemodel]
TCL_CMD_IMPL(OpencvDnnReadNetFromCaffe) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-prototxt")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -prototxt", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string prototxt = Tcl_GetString(args["-prototxt"]);
    std::string caffemodel = (args.count("-caffemodel")) ? Tcl_GetString(args["-caffemodel"]) : "";
    cv::dnn::Net net = cv::dnn::readNetFromCaffe(prototxt, caffemodel);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnReadNetFromTensorflow pb [pbtxt]
TCL_CMD_IMPL(OpencvDnnReadNetFromTensorflow) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-pb")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -pb", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string pb = Tcl_GetString(args["-pb"]);
    std::string pbtxt = (args.count("-pbtxt")) ? Tcl_GetString(args["-pbtxt"]) : "";
    cv::dnn::Net net = cv::dnn::readNetFromTensorflow(pb, pbtxt);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnReadNetFromONNX onnxfile
TCL_CMD_IMPL(OpencvDnnReadNetFromONNX) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-onnxfile")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -onnxfile", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string onnxfile = Tcl_GetString(args["-onnxfile"]);
    cv::dnn::Net net = cv::dnn::readNetFromONNX(onnxfile);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnReadNetFromDarknet cfg [weights]
TCL_CMD_IMPL(OpencvDnnReadNetFromDarknet) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-cfg")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -cfg", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string cfg = Tcl_GetString(args["-cfg"]);
    std::string weights = (args.count("-weights")) ? Tcl_GetString(args["-weights"]) : "";
    cv::dnn::Net net = cv::dnn::readNetFromDarknet(cfg, weights);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnGetLayer net_handle id_or_name
TCL_CMD_IMPL(OpencvDnnGetLayer) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-id_or_name")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -id_or_name", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::string id_or_name = Tcl_GetString(args["-id_or_name"]);
    int id = -1;
    if (Tcl_GetIntFromObj(interp, args["-id_or_name"], &id) == TCL_OK) {
        auto layer = it->second.getLayer(id);
        Tcl_SetObjResult(interp, Tcl_NewStringObj(layer ? layer->name.c_str() : "", -1));
    } else {
        int lid = it->second.getLayerId(id_or_name);
        auto layer = it->second.getLayer(lid);
        Tcl_SetObjResult(interp, Tcl_NewStringObj(layer ? layer->name.c_str() : "", -1));
    }
    return TCL_OK;
}
// opencv::dnnGetPerfProfile net_handle
TCL_CMD_IMPL(OpencvDnnGetPerfProfile) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::vector<double> timings;
    int64 t = it->second.getPerfProfile(timings);
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, result, Tcl_NewWideIntObj(t));
    Tcl_Obj* tlist = Tcl_NewListObj(0, nullptr);
    for (double d : timings) Tcl_ListObjAppendElement(interp, tlist, Tcl_NewDoubleObj(d));
    Tcl_ListObjAppendElement(interp, result, tlist);
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}
// opencv::dnnSetInputShape net_handle layerName shapeList
TCL_CMD_IMPL(OpencvDnnSetInputShape) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-layerName")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -layerName", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-shapeList")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -shapeList", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::string lname = Tcl_GetString(args["-layerName"]);
    int len; Tcl_Obj** slist;
    if (Tcl_ListObjGetElements(interp, args["-shapeList"], &len, &slist) != TCL_OK) return TCL_ERROR;
    std::vector<int> shape;
    for (int i=0; i<len; ++i) {
        int v; if (Tcl_GetIntFromObj(interp, slist[i], &v) != TCL_OK) return TCL_ERROR;
        shape.push_back(v);
    }
    it->second.setInputShape(lname, shape);
    return TCL_OK;
}
// opencv::dnnSetHalideScheduler net_handle scheduler
TCL_CMD_IMPL(OpencvDnnSetHalideScheduler) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-scheduler")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -scheduler", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    std::string sched = Tcl_GetString(args["-scheduler"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setHalideScheduler(sched);
    return TCL_OK;
}
// opencv::dnnGetParam net_handle layerName paramId
TCL_CMD_IMPL(OpencvDnnGetParam) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-layerName")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -layerName", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-paramId")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -paramId", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    std::string lname = Tcl_GetString(args["-layerName"]);
    int pid;
    if (Tcl_GetIntFromObj(interp, args["-paramId"], &pid) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat param = it->second.getParam(lname, pid);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, param));
    return TCL_OK;
}
// opencv::dnnSetParam net_handle layerName paramId valueMat
TCL_CMD_IMPL(OpencvDnnSetParam) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-layerName")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -layerName", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-paramId")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -paramId", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-valueMat")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -valueMat", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    std::string lname = Tcl_GetString(args["-layerName"]);
    int pid;
    if (Tcl_GetIntFromObj(interp, args["-paramId"], &pid) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat value = MatWrapper::GetMatFromObj(interp, args["-valueMat"]);
    it->second.setParam(lname, pid, value);
    return TCL_OK;
}
// opencv::dnnGetFLOPS net_handle inputShapes
TCL_CMD_IMPL(OpencvDnnGetFLOPS) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    if (!args.count("-inputShapes")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -inputShapes", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    int len; Tcl_Obj** slist;
    if (Tcl_ListObjGetElements(interp, args["-inputShapes"], &len, &slist) != TCL_OK) return TCL_ERROR;
    std::vector<std::vector<int>> shapes;
    for (int i=0; i<len; ++i) {
        int slen; Tcl_Obj** shapeList;
        if (Tcl_ListObjGetElements(interp, slist[i], &slen, &shapeList) != TCL_OK) return TCL_ERROR;
        std::vector<int> shape;
        for (int j=0; j<slen; ++j) {
            int v; if (Tcl_GetIntFromObj(interp, shapeList[j], &v) != TCL_OK) return TCL_ERROR;
            shape.push_back(v);
        }
        shapes.push_back(shape);
    }
    double flops = it->second.getFLOPS(shapes);
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(flops));
    return TCL_OK;
}
// opencv::dnnNetEmpty net_handle
TCL_CMD_IMPL(OpencvDnnNetEmpty) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(it->second.empty()));
    return TCL_OK;
}
// opencv::dnnNetDump net_handle
TCL_CMD_IMPL(OpencvDnnNetDump) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-net")) {
        Tcl_SetResult(interp, (char*)"Missing required argument: -net", TCL_STATIC);
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(args["-net"]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::string dump = it->second.dump();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(dump.c_str(), -1));
    return TCL_OK;
}

// Registration function for dnn commands
extern "C" DLLEXPORT void RegisterDnnCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::dnn::readNet", OpencvDnnReadNet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::setInput", OpencvDnnSetInput_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::forward", OpencvDnnForward_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::getLayerNames", OpencvDnnGetLayerNames_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::getUnconnectedOutLayers", OpencvDnnGetUnconnectedOutLayers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::setPreferableBackend", OpencvDnnSetPreferableBackend_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::setPreferableTarget", OpencvDnnSetPreferableTarget_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::blobFromImage", OpencvDnnBlobFromImage_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::blobFromImages", OpencvDnnBlobFromImages_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::readNetFromCaffe", OpencvDnnReadNetFromCaffe_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::readNetFromTensorflow", OpencvDnnReadNetFromTensorflow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::readNetFromONNX", OpencvDnnReadNetFromONNX_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::readNetFromDarknet", OpencvDnnReadNetFromDarknet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::getLayer", OpencvDnnGetLayer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::getPerfProfile", OpencvDnnGetPerfProfile_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::setInputShape", OpencvDnnSetInputShape_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::setHalideScheduler", OpencvDnnSetHalideScheduler_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::getParam", OpencvDnnGetParam_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::setParam", OpencvDnnSetParam_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::getFLOPS", OpencvDnnGetFLOPS_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::netEmpty", OpencvDnnNetEmpty_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnn::netDump", OpencvDnnNetDump_Cmd, nullptr, nullptr);
} 