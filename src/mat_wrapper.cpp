#include "opencv_tcl.h"
#include <tcl.h>

// Mat type constants
static const char* MAT_TYPE_NAMES[] = {
    "CV_8UC1", "CV_8UC2", "CV_8UC3", "CV_8UC4",
    "CV_8SC1", "CV_8SC2", "CV_8SC3", "CV_8SC4",
    "CV_16UC1", "CV_16UC2", "CV_16UC3", "CV_16UC4",
    "CV_16SC1", "CV_16SC2", "CV_16SC3", "CV_16SC4",
    "CV_32SC1", "CV_32SC2", "CV_32SC3", "CV_32SC4",
    "CV_32FC1", "CV_32FC2", "CV_32FC3", "CV_32FC4",
    "CV_64FC1", "CV_64FC2", "CV_64FC3", "CV_64FC4"
};

static const int MAT_TYPE_VALUES[] = {
    CV_8UC1, CV_8UC2, CV_8UC3, CV_8UC4,
    CV_8SC1, CV_8SC2, CV_8SC3, CV_8SC4,
    CV_16UC1, CV_16UC2, CV_16UC3, CV_16UC4,
    CV_16SC1, CV_16SC2, CV_16SC3, CV_16SC4,
    CV_32SC1, CV_32SC2, CV_32SC3, CV_32SC4,
    CV_32FC1, CV_32FC2, CV_32FC3, CV_32FC4,
    CV_64FC1, CV_64FC2, CV_64FC3, CV_64FC4
};

static const int NUM_MAT_TYPES = sizeof(MAT_TYPE_NAMES) / sizeof(MAT_TYPE_NAMES[0]);

// Get Mat type from string
static int GetMatTypeFromString(const char* typeStr) {
    for (int i = 0; i < NUM_MAT_TYPES; ++i) {
        if (strcmp(typeStr, MAT_TYPE_NAMES[i]) == 0) {
            return MAT_TYPE_VALUES[i];
        }
    }
    return -1;
}

// Create TCL object from Mat
Tcl_Obj* MatWrapper::CreateTclObj(Tcl_Interp* interp, const cv::Mat& mat) {
    // Create a unique name for the matrix
    static int matCounter = 0;
    std::string matName = "mat_" + std::to_string(matCounter++);
    
    // Store the matrix in global data
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data) {
        data->matrices[matName] = std::make_shared<MatWrapper>(mat, matName);
    }
    
    // Return the matrix name as TCL object
    return Tcl_NewStringObj(matName.c_str(), -1);
}

// Get Mat from TCL object
cv::Mat MatWrapper::GetMatFromObj(Tcl_Interp* interp, Tcl_Obj* obj) {
    const char* matName = Tcl_GetString(obj);
    
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data && data->matrices.find(matName) != data->matrices.end()) {
        return data->matrices[matName]->mat;
    }
    
    // Return empty matrix if not found
    return cv::Mat();
}

// Check if TCL object is a Mat
bool MatWrapper::IsMat(Tcl_Obj* obj) {
    const char* matName = Tcl_GetString(obj);
    return (strncmp(matName, "mat_", 4) == 0);
}

// mat_create command implementation
TCL_CMD_IMPL(OpencvMatCreate) {
    if (objc < 4) {
        Tcl_WrongNumArgs(interp, 1, objv, "rows cols type ?name?");
        return TCL_ERROR;
    }
    
    int rows, cols;
    if (Tcl_GetIntFromObj(interp, objv[1], &rows) != TCL_OK) {
        return TCL_ERROR;
    }
    if (Tcl_GetIntFromObj(interp, objv[2], &cols) != TCL_OK) {
        return TCL_ERROR;
    }
    
    const char* typeStr = Tcl_GetString(objv[3]);
    int matType = GetMatTypeFromString(typeStr);
    if (matType == -1) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid matrix type"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    // Create matrix
    cv::Mat mat(rows, cols, matType);
    
    // Set optional name
    std::string matName;
    if (objc > 4) {
        matName = Tcl_GetString(objv[4]);
    } else {
        static int matCounter = 0;
        matName = "mat_" + std::to_string(matCounter++);
    }
    
    // Store matrix
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data) {
        data->matrices[matName] = std::make_shared<MatWrapper>(mat, matName);
    }
    
    Tcl_SetObjResult(interp, Tcl_NewStringObj(matName.c_str(), -1));
    return TCL_OK;
}

// mat_destroy command implementation
TCL_CMD_IMPL(OpencvMatDestroy) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "mat_name");
        return TCL_ERROR;
    }
    
    const char* matName = Tcl_GetString(objv[1]);
    
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data) {
        data->matrices.erase(matName);
    }
    
    return TCL_OK;
}

// imread command implementation
TCL_CMD_IMPL(OpencvImread) {
    if (objc < 2 || objc > 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "filename ?flags?");
        return TCL_ERROR;
    }
    
    const char* filename = Tcl_GetString(objv[1]);
    int flags = cv::IMREAD_COLOR;
    
    if (objc == 3) {
        if (Tcl_GetIntFromObj(interp, objv[2], &flags) != TCL_OK) {
            return TCL_ERROR;
        }
    }
    
    cv::Mat img = cv::imread(filename, flags);
    if (img.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Failed to load image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, img));
    return TCL_OK;
}

// imwrite command implementation
TCL_CMD_IMPL(OpencvImwrite) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "filename mat");
        return TCL_ERROR;
    }
    
    const char* filename = Tcl_GetString(objv[1]);
    cv::Mat mat = MatWrapper::GetMatFromObj(interp, objv[2]);
    
    if (mat.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    std::vector<int> compression_params;
    bool success = cv::imwrite(filename, mat, compression_params);
    
    if (!success) {
        Tcl_SetResult(interp, const_cast<char*>("Failed to save image"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    return TCL_OK;
}

// imshow command implementation
TCL_CMD_IMPL(OpencvImshow) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "window_name mat");
        return TCL_ERROR;
    }
    
    const char* windowName = Tcl_GetString(objv[1]);
    cv::Mat mat = MatWrapper::GetMatFromObj(interp, objv[2]);
    
    if (mat.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid matrix"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    cv::imshow(windowName, mat);
    return TCL_OK;
}

// wait_key command implementation
TCL_CMD_IMPL(OpencvWaitKey) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "delay");
        return TCL_ERROR;
    }
    
    int delay;
    if (Tcl_GetIntFromObj(interp, objv[1], &delay) != TCL_OK) {
        return TCL_ERROR;
    }
    
    int key = cv::waitKey(delay);
    Tcl_SetObjResult(interp, Tcl_NewIntObj(key));
    return TCL_OK;
}

// destroy_all_windows command implementation
TCL_CMD_IMPL(OpencvDestroyAllWindows) {
    if (objc != 1) {
        Tcl_WrongNumArgs(interp, 1, objv, "");
        return TCL_ERROR;
    }
    
    cv::destroyAllWindows();
    return TCL_OK;
} 