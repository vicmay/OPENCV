#include "opencv_tcl.h"
#include <tcl.h>

// video_capture_create command implementation
TCL_CMD_IMPL(OpencvVideoCaptureCreate) {
    if (objc < 2 || objc > 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "source ?name?");
        return TCL_ERROR;
    }
    
    std::string source = Tcl_GetString(objv[1]);
    std::string capName;
    
    if (objc == 3) {
        capName = Tcl_GetString(objv[2]);
    } else {
        static int capCounter = 0;
        capName = "cap_" + std::to_string(capCounter++);
    }
    
    // Try to parse as device number first
    int device = -1;
    if (Tcl_GetIntFromObj(interp, objv[1], &device) == TCL_OK) {
        // It's a device number
        OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
        if (data) {
            data->captures[capName] = std::make_shared<VideoCaptureWrapper>(device, capName);
        }
    } else {
        // It's a filename
        OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
        if (data) {
            data->captures[capName] = std::make_shared<VideoCaptureWrapper>(source, capName);
        }
    }
    
    // Check if capture was successful
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data && data->captures.find(capName) != data->captures.end()) {
        if (!data->captures[capName]->cap.isOpened()) {
            Tcl_SetResult(interp, const_cast<char*>("Failed to open video capture"), TCL_STATIC);
            return TCL_ERROR;
        }
    }
    
    Tcl_SetObjResult(interp, Tcl_NewStringObj(capName.c_str(), -1));
    return TCL_OK;
}

// video_capture_read command implementation
TCL_CMD_IMPL(OpencvVideoCaptureRead) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_name");
        return TCL_ERROR;
    }
    
    const char* capName = Tcl_GetString(objv[1]);
    
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (!data || data->captures.find(capName) == data->captures.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid capture name"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    cv::Mat frame;
    bool success = data->captures[capName]->cap.read(frame);
    
    if (!success || frame.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Failed to read frame"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    Tcl_SetObjResult(interp, MatWrapper::CreateTclObj(interp, frame));
    return TCL_OK;
}

// video_capture_release command implementation
TCL_CMD_IMPL(OpencvVideoCaptureRelease) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "cap_name");
        return TCL_ERROR;
    }
    
    const char* capName = Tcl_GetString(objv[1]);
    
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data) {
        data->captures.erase(capName);
    }
    
    return TCL_OK;
}

// video_writer_create command implementation
TCL_CMD_IMPL(OpencvVideoWriterCreate) {
    if (objc < 5 || objc > 6) {
        Tcl_WrongNumArgs(interp, 1, objv, "filename fourcc fps size ?name?");
        return TCL_ERROR;
    }
    
    const char* filename = Tcl_GetString(objv[1]);
    
    int fourcc;
    if (Tcl_GetIntFromObj(interp, objv[2], &fourcc) != TCL_OK) {
        return TCL_ERROR;
    }
    
    double fps;
    if (Tcl_GetDoubleFromObj(interp, objv[3], &fps) != TCL_OK) {
        return TCL_ERROR;
    }
    
    cv::Size size = OpenCVUtils::GetSizeFromList(interp, objv[4]);
    if (size.width <= 0 || size.height <= 0) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid size"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    std::string writerName;
    if (objc == 6) {
        writerName = Tcl_GetString(objv[5]);
    } else {
        static int writerCounter = 0;
        writerName = "writer_" + std::to_string(writerCounter++);
    }
    
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data) {
        data->writers[writerName] = std::make_shared<VideoWriterWrapper>(filename, fourcc, fps, size, writerName);
    }
    
    // Check if writer was successful
    if (data && data->writers.find(writerName) != data->writers.end()) {
        if (!data->writers[writerName]->writer.isOpened()) {
            Tcl_SetResult(interp, const_cast<char*>("Failed to create video writer"), TCL_STATIC);
            return TCL_ERROR;
        }
    }
    
    Tcl_SetObjResult(interp, Tcl_NewStringObj(writerName.c_str(), -1));
    return TCL_OK;
}

// video_writer_write command implementation
TCL_CMD_IMPL(OpencvVideoWriterWrite) {
    if (objc != 3) {
        Tcl_WrongNumArgs(interp, 1, objv, "writer_name frame");
        return TCL_ERROR;
    }
    
    const char* writerName = Tcl_GetString(objv[1]);
    cv::Mat frame = MatWrapper::GetMatFromObj(interp, objv[2]);
    
    if (frame.empty()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid frame"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (!data || data->writers.find(writerName) == data->writers.end()) {
        Tcl_SetResult(interp, const_cast<char*>("Invalid writer name"), TCL_STATIC);
        return TCL_ERROR;
    }
    
    data->writers[writerName]->writer.write(frame);
    return TCL_OK;
}

// video_writer_release command implementation
TCL_CMD_IMPL(OpencvVideoWriterRelease) {
    if (objc != 2) {
        Tcl_WrongNumArgs(interp, 1, objv, "writer_name");
        return TCL_ERROR;
    }
    
    const char* writerName = Tcl_GetString(objv[1]);
    
    OpenCVData* data = OpenCVUtils::GetOpenCVData(interp);
    if (data) {
        data->writers.erase(writerName);
    }
    
    return TCL_OK;
} 