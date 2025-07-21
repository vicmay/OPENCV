#include "opencv_tcl.h"
#include <tcl.h>

// Convert TCL list to cv::Point
cv::Point OpenCVUtils::GetPointFromList(Tcl_Interp* interp, Tcl_Obj* listObj) {
    int listLen;
    Tcl_Obj** listElements;
    
    if (Tcl_ListObjGetElements(interp, listObj, &listLen, &listElements) != TCL_OK) {
        return cv::Point(0, 0);
    }
    
    if (listLen < 2) {
        return cv::Point(0, 0);
    }
    
    int x, y;
    if (Tcl_GetIntFromObj(interp, listElements[0], &x) != TCL_OK ||
        Tcl_GetIntFromObj(interp, listElements[1], &y) != TCL_OK) {
        return cv::Point(0, 0);
    }
    
    return cv::Point(x, y);
}

// Convert cv::Point to TCL list
Tcl_Obj* OpenCVUtils::CreatePointList(Tcl_Interp* interp, const cv::Point& point) {
    Tcl_Obj* listObj = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewIntObj(point.x));
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewIntObj(point.y));
    return listObj;
}

// Convert TCL list to cv::Size
cv::Size OpenCVUtils::GetSizeFromList(Tcl_Interp* interp, Tcl_Obj* listObj) {
    int listLen;
    Tcl_Obj** listElements;
    
    if (Tcl_ListObjGetElements(interp, listObj, &listLen, &listElements) != TCL_OK) {
        return cv::Size(0, 0);
    }
    
    if (listLen < 2) {
        return cv::Size(0, 0);
    }
    
    int width, height;
    if (Tcl_GetIntFromObj(interp, listElements[0], &width) != TCL_OK ||
        Tcl_GetIntFromObj(interp, listElements[1], &height) != TCL_OK) {
        return cv::Size(0, 0);
    }
    
    return cv::Size(width, height);
}

// Convert cv::Size to TCL list
Tcl_Obj* OpenCVUtils::CreateSizeList(Tcl_Interp* interp, const cv::Size& size) {
    Tcl_Obj* listObj = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewIntObj(size.width));
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewIntObj(size.height));
    return listObj;
}

// Convert TCL list to cv::Scalar
cv::Scalar OpenCVUtils::GetScalarFromList(Tcl_Interp* interp, Tcl_Obj* listObj) {
    int listLen;
    Tcl_Obj** listElements;
    
    if (Tcl_ListObjGetElements(interp, listObj, &listLen, &listElements) != TCL_OK) {
        return cv::Scalar(0, 0, 0, 0);
    }
    
    double values[4] = {0, 0, 0, 0};
    int numValues = std::min(listLen, 4);
    
    for (int i = 0; i < numValues; ++i) {
        if (Tcl_GetDoubleFromObj(interp, listElements[i], &values[i]) != TCL_OK) {
            values[i] = 0.0;
        }
    }
    
    return cv::Scalar(values[0], values[1], values[2], values[3]);
}

// Convert cv::Scalar to TCL list
Tcl_Obj* OpenCVUtils::CreateScalarList(Tcl_Interp* interp, const cv::Scalar& scalar) {
    Tcl_Obj* listObj = Tcl_NewListObj(0, nullptr);
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewDoubleObj(scalar[0]));
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewDoubleObj(scalar[1]));
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewDoubleObj(scalar[2]));
    Tcl_ListObjAppendElement(interp, listObj, Tcl_NewDoubleObj(scalar[3]));
    return listObj;
} 

// --- OpenCVData management ---
static const char* OPENCV_DATA_KEY = "OpenCVDataAssoc";

OpenCVData* OpenCVUtils::GetOpenCVData(Tcl_Interp* interp) {
    return static_cast<OpenCVData*>(Tcl_GetAssocData(interp, OPENCV_DATA_KEY, nullptr));
}

void OpenCVUtils::InitOpenCVData(Tcl_Interp* interp) {
    if (!Tcl_GetAssocData(interp, OPENCV_DATA_KEY, nullptr)) {
        auto* data = new OpenCVData();
        Tcl_SetAssocData(interp, OPENCV_DATA_KEY, [](ClientData cdata, Tcl_Interp*) {
            delete static_cast<OpenCVData*>(cdata);
        }, data);
    }
}

void OpenCVUtils::CleanupOpenCVData(Tcl_Interp* interp) {
    Tcl_DeleteAssocData(interp, OPENCV_DATA_KEY);
} 