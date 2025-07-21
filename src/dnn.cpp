#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/dnn.hpp>
#include <unordered_map>
#include <string>
#include <vector>

// Handle management for dnn::Net objects
static std::unordered_map<std::string, cv::dnn::Net> net_handles;
static int net_counter = 0;

// opencv::dnnReadNet modelPath [configPath] [framework]
TCL_CMD_IMPL(OpencvDnnReadNet) {
    if (objc < 2 || objc > 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "modelPath ?configPath? ?framework?");
        return TCL_ERROR;
    }
    std::string model = Tcl_GetString(objv[1]);
    std::string config = (objc >= 3) ? Tcl_GetString(objv[2]) : "";
    std::string framework = (objc == 4) ? Tcl_GetString(objv[3]) : "";
    cv::dnn::Net net = cv::dnn::readNet(model, config, framework);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}

// opencv::dnnSetInput net_handle blob
TCL_CMD_IMPL(OpencvDnnSetInput) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle blob");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat blob = MatWrapper::GetMatFromObj(interp, objv[2]);
    it->second.setInput(blob);
    return TCL_OK;
}

// opencv::dnnForward net_handle [outputName]
TCL_CMD_IMPL(OpencvDnnForward) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle ?outputName?");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat out;
    if (objc == 3) {
        std::string outName = Tcl_GetString(objv[2]);
        out = it->second.forward(outName);
    } else {
        out = it->second.forward();
    }
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, out));
    return TCL_OK;
}

// opencv::dnnGetLayerNames net_handle
TCL_CMD_IMPL(OpencvDnnGetLayerNames) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::vector<std::string> names = it->second.getLayerNames();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (const auto& n : names) Tcl_ListObjAppendElement(interp, result, Tcl_NewStringObj(n.c_str(), -1));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::dnnGetUnconnectedOutLayers net_handle
TCL_CMD_IMPL(OpencvDnnGetUnconnectedOutLayers) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::vector<int> idxs = it->second.getUnconnectedOutLayers();
    Tcl_Obj* result = Tcl_NewListObj(0, nullptr);
    for (int i : idxs) Tcl_ListObjAppendElement(interp, result, Tcl_NewIntObj(i));
    Tcl_SetObjResult(interp, result);
    return TCL_OK;
}

// opencv::dnnSetPreferableBackend net_handle backendId
TCL_CMD_IMPL(OpencvDnnSetPreferableBackend) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle backendId");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    int backend;
    if (Tcl_GetIntFromObj(interp, objv[2], &backend) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setPreferableBackend(backend);
    return TCL_OK;
}

// opencv::dnnSetPreferableTarget net_handle targetId
TCL_CMD_IMPL(OpencvDnnSetPreferableTarget) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle targetId");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    int target;
    if (Tcl_GetIntFromObj(interp, objv[2], &target) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setPreferableTarget(target);
    return TCL_OK;
}

// opencv::dnnBlobFromImage image scalefactor size mean swapRB crop
TCL_CMD_IMPL(OpencvDnnBlobFromImage) {
    if (objc != 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "image scalefactor size mean swapRB crop");
        return TCL_ERROR;
    }
    cv::Mat img = MatWrapper::GetMatFromObj(interp, objv[1]);
    double scalefactor; if (Tcl_GetDoubleFromObj(interp, objv[2], &scalefactor) != TCL_OK) return TCL_ERROR;
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[3], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    int meanlen; Tcl_Obj** meanlist;
    if (Tcl_ListObjGetElements(interp, objv[4], &meanlen, &meanlist) != TCL_OK || meanlen != 3) return TCL_ERROR;
    double m0, m1, m2;
    Tcl_GetDoubleFromObj(interp, meanlist[0], &m0);
    Tcl_GetDoubleFromObj(interp, meanlist[1], &m1);
    Tcl_GetDoubleFromObj(interp, meanlist[2], &m2);
    int swapRB, crop;
    if (Tcl_GetIntFromObj(interp, objv[5], &swapRB) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[6], &crop) != TCL_OK) return TCL_ERROR;
    cv::Mat blob = cv::dnn::blobFromImage(img, scalefactor, cv::Size(w, h), cv::Scalar(m0, m1, m2), swapRB, crop);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, blob));
    return TCL_OK;
}

// opencv::dnnBlobFromImages imageList scalefactor size mean swapRB crop
TCL_CMD_IMPL(OpencvDnnBlobFromImages) {
    if (objc != 7) {
        Tcl_WrongNumArgs(interp, 1, objv, "imageList scalefactor size mean swapRB crop");
        return TCL_ERROR;
    }
    int listLen; Tcl_Obj** listElems;
    if (Tcl_ListObjGetElements(interp, objv[1], &listLen, &listElems) != TCL_OK || listLen < 1) return TCL_ERROR;
    std::vector<cv::Mat> images;
    for (int i = 0; i < listLen; ++i) {
        cv::Mat img = MatWrapper::GetMatFromObj(interp, listElems[i]);
        if (img.empty()) return TCL_ERROR;
        images.push_back(img);
    }
    double scalefactor; if (Tcl_GetDoubleFromObj(interp, objv[2], &scalefactor) != TCL_OK) return TCL_ERROR;
    int szlen; Tcl_Obj** szlist;
    if (Tcl_ListObjGetElements(interp, objv[3], &szlen, &szlist) != TCL_OK || szlen != 2) return TCL_ERROR;
    int w, h; Tcl_GetIntFromObj(interp, szlist[0], &w); Tcl_GetIntFromObj(interp, szlist[1], &h);
    int meanlen; Tcl_Obj** meanlist;
    if (Tcl_ListObjGetElements(interp, objv[4], &meanlen, &meanlist) != TCL_OK || meanlen != 3) return TCL_ERROR;
    double m0, m1, m2;
    Tcl_GetDoubleFromObj(interp, meanlist[0], &m0);
    Tcl_GetDoubleFromObj(interp, meanlist[1], &m1);
    Tcl_GetDoubleFromObj(interp, meanlist[2], &m2);
    int swapRB, crop;
    if (Tcl_GetIntFromObj(interp, objv[5], &swapRB) != TCL_OK) return TCL_ERROR;
    if (Tcl_GetIntFromObj(interp, objv[6], &crop) != TCL_OK) return TCL_ERROR;
    cv::Mat blob = cv::dnn::blobFromImages(images, scalefactor, cv::Size(w, h), cv::Scalar(m0, m1, m2), swapRB, crop);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, blob));
    return TCL_OK;
}

// opencv::dnnReadNetFromCaffe prototxt [caffemodel]
TCL_CMD_IMPL(OpencvDnnReadNetFromCaffe) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "prototxt ?caffemodel?");
        return TCL_ERROR;
    }
    std::string prototxt = Tcl_GetString(objv[1]);
    std::string caffemodel = (objc == 3) ? Tcl_GetString(objv[2]) : "";
    cv::dnn::Net net = cv::dnn::readNetFromCaffe(prototxt, caffemodel);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnReadNetFromTensorflow pb [pbtxt]
TCL_CMD_IMPL(OpencvDnnReadNetFromTensorflow) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "pb ?pbtxt?");
        return TCL_ERROR;
    }
    std::string pb = Tcl_GetString(objv[1]);
    std::string pbtxt = (objc == 3) ? Tcl_GetString(objv[2]) : "";
    cv::dnn::Net net = cv::dnn::readNetFromTensorflow(pb, pbtxt);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnReadNetFromONNX onnxfile
TCL_CMD_IMPL(OpencvDnnReadNetFromONNX) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "onnxfile");
        return TCL_ERROR;
    }
    std::string onnxfile = Tcl_GetString(objv[1]);
    cv::dnn::Net net = cv::dnn::readNetFromONNX(onnxfile);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnReadNetFromDarknet cfg [weights]
TCL_CMD_IMPL(OpencvDnnReadNetFromDarknet) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "cfg ?weights?");
        return TCL_ERROR;
    }
    std::string cfg = Tcl_GetString(objv[1]);
    std::string weights = (objc == 3) ? Tcl_GetString(objv[2]) : "";
    cv::dnn::Net net = cv::dnn::readNetFromDarknet(cfg, weights);
    std::string handle = "dnn_" + std::to_string(++net_counter);
    net_handles[handle] = net;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// opencv::dnnGetLayer net_handle id_or_name
TCL_CMD_IMPL(OpencvDnnGetLayer) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle id_or_name");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::string id_or_name = Tcl_GetString(objv[2]);
    int id = -1;
    if (Tcl_GetIntFromObj(interp, objv[2], &id) == TCL_OK) {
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
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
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
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle layerName shapeList");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::string lname = Tcl_GetString(objv[2]);
    int len; Tcl_Obj** slist;
    if (Tcl_ListObjGetElements(interp, objv[3], &len, &slist) != TCL_OK) return TCL_ERROR;
    std::vector<int> shape;
    for (int i=0; i<len; ++i) {
        int v; if (Tcl_GetIntFromObj(interp, slist[i], &v) != TCL_OK) return TCL_ERROR;
        shape.push_back(v);
    }
    it->second.setInputShape(lname, shape);
    return TCL_OK;
}
// opencv::dnnEnableWinograd net_handle enable
TCL_CMD_IMPL(OpencvDnnEnableWinograd) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle enable");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    int enable;
    if (Tcl_GetIntFromObj(interp, objv[2], &enable) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.enableWinograd(enable != 0);
    return TCL_OK;
}
// opencv::dnnSetHalideScheduler net_handle scheduler
TCL_CMD_IMPL(OpencvDnnSetHalideScheduler) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle scheduler");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    std::string sched = Tcl_GetString(objv[2]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.setHalideScheduler(sched);
    return TCL_OK;
}
// opencv::dnnGetParam net_handle layerName paramId
TCL_CMD_IMPL(OpencvDnnGetParam) {
    if (objc != 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle layerName paramId");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    std::string lname = Tcl_GetString(objv[2]);
    int pid;
    if (Tcl_GetIntFromObj(interp, objv[3], &pid) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat param = it->second.getParam(lname, pid);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, param));
    return TCL_OK;
}
// opencv::dnnSetParam net_handle layerName paramId valueMat
TCL_CMD_IMPL(OpencvDnnSetParam) {
    if (objc != 5) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle layerName paramId valueMat");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    std::string lname = Tcl_GetString(objv[2]);
    int pid;
    if (Tcl_GetIntFromObj(interp, objv[3], &pid) != TCL_OK) return TCL_ERROR;
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    cv::Mat value = MatWrapper::GetMatFromObj(interp, objv[4]);
    it->second.setParam(lname, pid, value);
    return TCL_OK;
}
// opencv::dnnGetFLOPS net_handle [inputShapes]
TCL_CMD_IMPL(OpencvDnnGetFLOPS) {
    if (objc != 2 && objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle ?inputShapes?");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    double flops = 0.0;
    if (objc == 3) {
        int len; Tcl_Obj** slist;
        if (Tcl_ListObjGetElements(interp, objv[2], &len, &slist) != TCL_OK) return TCL_ERROR;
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
        flops = it->second.getFLOPS(shapes);
    } else {
        flops = it->second.getFLOPS();
    }
    Tcl_SetObjResult(interp, Tcl_NewDoubleObj(flops));
    return TCL_OK;
}
// opencv::dnnNetEmpty net_handle
TCL_CMD_IMPL(OpencvDnnNetEmpty) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    Tcl_SetObjResult(interp, Tcl_NewBooleanObj(it->second.empty()));
    return TCL_OK;
}
// opencv::dnnNetSave net_handle filename
TCL_CMD_IMPL(OpencvDnnNetSave) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle filename");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    std::string filename = Tcl_GetString(objv[2]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    it->second.save(filename);
    return TCL_OK;
}
// opencv::dnnNetDump net_handle
TCL_CMD_IMPL(OpencvDnnNetDump) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "net_handle");
        return TCL_ERROR;
    }
    std::string handle = Tcl_GetString(objv[1]);
    auto it = net_handles.find(handle);
    if (it == net_handles.end()) return TCL_ERROR;
    std::string dump = it->second.dump();
    Tcl_SetObjResult(interp, Tcl_NewStringObj(dump.c_str(), -1));
    return TCL_OK;
}

extern "C" void RegisterDnnCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::dnnReadNet", OpencvDnnReadNet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetInput", OpencvDnnSetInput_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnForward", OpencvDnnForward_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetLayerNames", OpencvDnnGetLayerNames_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetUnconnectedOutLayers", OpencvDnnGetUnconnectedOutLayers_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetPreferableBackend", OpencvDnnSetPreferableBackend_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetPreferableTarget", OpencvDnnSetPreferableTarget_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnBlobFromImage", OpencvDnnBlobFromImage_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnBlobFromImages", OpencvDnnBlobFromImages_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnReadNetFromCaffe", OpencvDnnReadNetFromCaffe_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnReadNetFromTensorflow", OpencvDnnReadNetFromTensorflow_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnReadNetFromONNX", OpencvDnnReadNetFromONNX_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnReadNetFromDarknet", OpencvDnnReadNetFromDarknet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetLayer", OpencvDnnGetLayer_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetPerfProfile", OpencvDnnGetPerfProfile_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetInputShape", OpencvDnnSetInputShape_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnEnableWinograd", OpencvDnnEnableWinograd_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetHalideScheduler", OpencvDnnSetHalideScheduler_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetParam", OpencvDnnGetParam_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnSetParam", OpencvDnnSetParam_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnGetFLOPS", OpencvDnnGetFLOPS_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnNetEmpty", OpencvDnnNetEmpty_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnNetSave", OpencvDnnNetSave_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::dnnNetDump", OpencvDnnNetDump_Cmd, nullptr, nullptr);
} 