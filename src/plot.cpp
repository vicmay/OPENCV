#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/plot.hpp>
#include <string>
#include <unordered_map>

using namespace cv;
using namespace cv::plot;

// Handle management for Plot2d
static std::unordered_map<std::string, Ptr<Plot2d>> plot2d_handles;
static int plot2d_counter = 0;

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

// TCL: opencv::plot::createPlot2d -y mat ?-x mat?
TCL_CMD_IMPL(OpencvPlotCreatePlot2d) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-y")) { Tcl_SetResult(interp, (char*)"Missing required argument: -y", TCL_STATIC); return TCL_ERROR; }
    cv::Mat y = MatWrapper::GetMatFromObj(interp, args["-y"]);
    if (y.empty()) { fprintf(stderr, "[DEBUG] y Mat is empty!\n"); }
    else { fprintf(stderr, "[DEBUG] y: type=%d rows=%d cols=%d\n", y.type(), y.rows, y.cols); }
    Ptr<Plot2d> plot;
    if (args.count("-x")) {
        cv::Mat x = MatWrapper::GetMatFromObj(interp, args["-x"]);
        if (x.empty()) { fprintf(stderr, "[DEBUG] x Mat is empty!\n"); }
        else { fprintf(stderr, "[DEBUG] x: type=%d rows=%d cols=%d\n", x.type(), x.rows, x.cols); }
        plot = Plot2d::create(x, y);
    } else {
        plot = Plot2d::create(y);
    }
    std::string handle = "plot2d_" + std::to_string(++plot2d_counter);
    plot2d_handles[handle] = plot;
    Tcl_SetObjResult(interp, Tcl_NewStringObj(handle.c_str(), -1));
    return TCL_OK;
}
// TCL: opencv::plot::plot2dSet -handle val -property val ...
TCL_CMD_IMPL(OpencvPlot2dSet) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = plot2d_handles.find(handle);
    if (it == plot2d_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid Plot2d handle", TCL_STATIC); return TCL_ERROR; }
    Ptr<Plot2d> plot = it->second;
    // Setters
    if (args.count("-minX")) { double v; Tcl_GetDoubleFromObj(interp, args["-minX"], &v); plot->setMinX(v); }
    if (args.count("-minY")) { double v; Tcl_GetDoubleFromObj(interp, args["-minY"], &v); plot->setMinY(v); }
    if (args.count("-maxX")) { double v; Tcl_GetDoubleFromObj(interp, args["-maxX"], &v); plot->setMaxX(v); }
    if (args.count("-maxY")) { double v; Tcl_GetDoubleFromObj(interp, args["-maxY"], &v); plot->setMaxY(v); }
    if (args.count("-plotLineWidth")) { int v; Tcl_GetIntFromObj(interp, args["-plotLineWidth"], &v); plot->setPlotLineWidth(v); }
    if (args.count("-needPlotLine")) { int v; Tcl_GetBooleanFromObj(interp, args["-needPlotLine"], &v); plot->setNeedPlotLine(v != 0); }
    if (args.count("-plotLineColor")) {
        Tcl_Obj* colorList = args["-plotLineColor"];
        int len = 0; Tcl_ListObjLength(interp, colorList, &len);
        if (len == 3) {
            Tcl_Obj* rObj; Tcl_Obj* gObj; Tcl_Obj* bObj;
            Tcl_ListObjIndex(interp, colorList, 0, &rObj);
            Tcl_ListObjIndex(interp, colorList, 1, &gObj);
            Tcl_ListObjIndex(interp, colorList, 2, &bObj);
            double r, g, b;
            Tcl_GetDoubleFromObj(interp, rObj, &r);
            Tcl_GetDoubleFromObj(interp, gObj, &g);
            Tcl_GetDoubleFromObj(interp, bObj, &b);
            plot->setPlotLineColor(Scalar(b, g, r));
        }
    }
    if (args.count("-plotBackgroundColor")) {
        Tcl_Obj* colorList = args["-plotBackgroundColor"];
        int len = 0; Tcl_ListObjLength(interp, colorList, &len);
        if (len == 3) {
            Tcl_Obj* rObj; Tcl_Obj* gObj; Tcl_Obj* bObj;
            Tcl_ListObjIndex(interp, colorList, 0, &rObj);
            Tcl_ListObjIndex(interp, colorList, 1, &gObj);
            Tcl_ListObjIndex(interp, colorList, 2, &bObj);
            double r, g, b;
            Tcl_GetDoubleFromObj(interp, rObj, &r);
            Tcl_GetDoubleFromObj(interp, gObj, &g);
            Tcl_GetDoubleFromObj(interp, bObj, &b);
            plot->setPlotBackgroundColor(Scalar(b, g, r));
        }
    }
    if (args.count("-plotAxisColor")) {
        Tcl_Obj* colorList = args["-plotAxisColor"];
        int len = 0; Tcl_ListObjLength(interp, colorList, &len);
        if (len == 3) {
            Tcl_Obj* rObj; Tcl_Obj* gObj; Tcl_Obj* bObj;
            Tcl_ListObjIndex(interp, colorList, 0, &rObj);
            Tcl_ListObjIndex(interp, colorList, 1, &gObj);
            Tcl_ListObjIndex(interp, colorList, 2, &bObj);
            double r, g, b;
            Tcl_GetDoubleFromObj(interp, rObj, &r);
            Tcl_GetDoubleFromObj(interp, gObj, &g);
            Tcl_GetDoubleFromObj(interp, bObj, &b);
            plot->setPlotAxisColor(Scalar(b, g, r));
        }
    }
    if (args.count("-plotGridColor")) {
        Tcl_Obj* colorList = args["-plotGridColor"];
        int len = 0; Tcl_ListObjLength(interp, colorList, &len);
        if (len == 3) {
            Tcl_Obj* rObj; Tcl_Obj* gObj; Tcl_Obj* bObj;
            Tcl_ListObjIndex(interp, colorList, 0, &rObj);
            Tcl_ListObjIndex(interp, colorList, 1, &gObj);
            Tcl_ListObjIndex(interp, colorList, 2, &bObj);
            double r, g, b;
            Tcl_GetDoubleFromObj(interp, rObj, &r);
            Tcl_GetDoubleFromObj(interp, gObj, &g);
            Tcl_GetDoubleFromObj(interp, bObj, &b);
            plot->setPlotGridColor(Scalar(b, g, r));
        }
    }
    if (args.count("-plotTextColor")) {
        Tcl_Obj* colorList = args["-plotTextColor"];
        int len = 0; Tcl_ListObjLength(interp, colorList, &len);
        if (len == 3) {
            Tcl_Obj* rObj; Tcl_Obj* gObj; Tcl_Obj* bObj;
            Tcl_ListObjIndex(interp, colorList, 0, &rObj);
            Tcl_ListObjIndex(interp, colorList, 1, &gObj);
            Tcl_ListObjIndex(interp, colorList, 2, &bObj);
            double r, g, b;
            Tcl_GetDoubleFromObj(interp, rObj, &r);
            Tcl_GetDoubleFromObj(interp, gObj, &g);
            Tcl_GetDoubleFromObj(interp, bObj, &b);
            plot->setPlotTextColor(Scalar(b, g, r));
        }
    }
    if (args.count("-plotSize")) {
        Tcl_Obj* sizeList = args["-plotSize"];
        int len = 0; Tcl_ListObjLength(interp, sizeList, &len);
        if (len == 2) {
            Tcl_Obj* wObj; Tcl_Obj* hObj;
            Tcl_ListObjIndex(interp, sizeList, 0, &wObj);
            Tcl_ListObjIndex(interp, sizeList, 1, &hObj);
            int w, h;
            Tcl_GetIntFromObj(interp, wObj, &w);
            Tcl_GetIntFromObj(interp, hObj, &h);
            plot->setPlotSize(w, h);
        }
    }
    if (args.count("-showGrid")) { int v; Tcl_GetBooleanFromObj(interp, args["-showGrid"], &v); plot->setShowGrid(v != 0); }
    if (args.count("-showText")) { int v; Tcl_GetBooleanFromObj(interp, args["-showText"], &v); plot->setShowText(v != 0); }
    if (args.count("-gridLinesNumber")) { int v; Tcl_GetIntFromObj(interp, args["-gridLinesNumber"], &v); plot->setGridLinesNumber(v); }
    if (args.count("-invertOrientation")) { int v; Tcl_GetBooleanFromObj(interp, args["-invertOrientation"], &v); plot->setInvertOrientation(v != 0); }
    if (args.count("-pointIdxToPrint")) { int v; Tcl_GetIntFromObj(interp, args["-pointIdxToPrint"], &v); plot->setPointIdxToPrint(v); }
    return TCL_OK;
}
// TCL: opencv::plot::plot2dRender -handle val
TCL_CMD_IMPL(OpencvPlot2dRender) {
    std::map<std::string, Tcl_Obj*> args;
    if (parse_named_args(interp, objc, objv, args) != TCL_OK) return TCL_ERROR;
    if (!args.count("-handle")) { Tcl_SetResult(interp, (char*)"Missing -handle", TCL_STATIC); return TCL_ERROR; }
    std::string handle = Tcl_GetString(args["-handle"]);
    auto it = plot2d_handles.find(handle);
    if (it == plot2d_handles.end()) { Tcl_SetResult(interp, (char*)"Invalid Plot2d handle", TCL_STATIC); return TCL_ERROR; }
    cv::Mat plotResult;
    it->second->render(plotResult);
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, plotResult));
    return TCL_OK;
}
// Registration function
extern "C" DLLEXPORT void RegisterPlotCommands(Tcl_Interp* interp) {
    Tcl_CreateObjCommand(interp, "opencv::plot::createPlot2d", OpencvPlotCreatePlot2d_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::plot::plot2dSet", OpencvPlot2dSet_Cmd, nullptr, nullptr);
    Tcl_CreateObjCommand(interp, "opencv::plot::plot2dRender", OpencvPlot2dRender_Cmd, nullptr, nullptr);
} 