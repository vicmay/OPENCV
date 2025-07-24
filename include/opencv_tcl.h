#ifndef OPENCV_TCL_H
#define OPENCV_TCL_H

#include <tcl.h>
#include <opencv2/opencv.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/features2d.hpp>
#include <opencv2/videoio.hpp>
#include <string>
#include <memory>
#include <unordered_map>

// TCL OpenCV extension version
#define OPENCV_TCL_VERSION "1.0.0"

// Utility macros for TCL command registration
#define TCL_CMD_DECL(name) int name##_Cmd(ClientData clientData, Tcl_Interp *interp, int objc, Tcl_Obj *const objv[])
#define TCL_CMD_IMPL(name) int name##_Cmd(ClientData clientData, Tcl_Interp *interp, int objc, Tcl_Obj *const objv[])

// OpenCV Mat wrapper class
class MatWrapper {
public:
    cv::Mat mat;
    std::string name;
    
    MatWrapper() = default;
    MatWrapper(const cv::Mat& m, const std::string& n = "") : mat(m), name(n) {}
    
    // Get TCL object from Mat (returns a handle string using the global handle system)
    static Tcl_Obj* CreateTclObj(Tcl_Interp* interp, const cv::Mat& mat);
    
    // Get Mat from TCL object (handle string, using the global handle system)
    static cv::Mat GetMatFromObj(Tcl_Interp* interp, Tcl_Obj* obj);
    
    // Check if TCL object is a Mat
    static bool IsMat(Tcl_Obj* obj);

    static Tcl_Obj* NewObjFromMat(const cv::Mat& mat);
};

// VideoCapture wrapper
class VideoCaptureWrapper {
public:
    cv::VideoCapture cap;
    std::string name;
    
    VideoCaptureWrapper() = default;
    VideoCaptureWrapper(const std::string& filename, const std::string& n = "") 
        : cap(filename), name(n) {}
    VideoCaptureWrapper(int device, const std::string& n = "") 
        : cap(device), name(n) {}
};

// VideoWriter wrapper
class VideoWriterWrapper {
public:
    cv::VideoWriter writer;
    std::string name;
    
    VideoWriterWrapper() = default;
    VideoWriterWrapper(const std::string& filename, int fourcc, double fps, 
                      const cv::Size& size, const std::string& n = "")
        : writer(filename, fourcc, fps, size), name(n) {}
};

// Global storage for OpenCV objects
struct OpenCVData {
    std::unordered_map<std::string, std::shared_ptr<MatWrapper>> matrices;
    std::unordered_map<std::string, std::shared_ptr<VideoCaptureWrapper>> captures;
    std::unordered_map<std::string, std::shared_ptr<VideoWriterWrapper>> writers;
};

// Function declarations for core operations
TCL_CMD_DECL(OpencvMatCreate);
TCL_CMD_DECL(OpencvMatDestroy);
TCL_CMD_DECL(OpencvImread);
TCL_CMD_DECL(OpencvImwrite);
TCL_CMD_DECL(OpencvImshow);
TCL_CMD_DECL(OpencvWaitKey);
TCL_CMD_DECL(OpencvDestroyAllWindows);

// Function declarations for image processing
TCL_CMD_DECL(OpencvGaussianBlur);
TCL_CMD_DECL(OpencvCvtColor);
TCL_CMD_DECL(OpencvThreshold);
TCL_CMD_DECL(OpencvCanny);
TCL_CMD_DECL(OpencvResize);
TCL_CMD_DECL(OpencvFlip);

// Function declarations for video operations
TCL_CMD_DECL(OpencvVideoCaptureCreate);
TCL_CMD_DECL(OpencvVideoCaptureRead);
TCL_CMD_DECL(OpencvVideoCaptureRelease);
TCL_CMD_DECL(OpencvVideoWriterCreate);
TCL_CMD_DECL(OpencvVideoWriterWrite);
TCL_CMD_DECL(OpencvVideoWriterRelease);

// Function declarations for drawing
TCL_CMD_DECL(OpencvLine);
TCL_CMD_DECL(OpencvRectangle);
TCL_CMD_DECL(OpencvCircle);
TCL_CMD_DECL(OpencvPutText);

// Function declarations for feature detection
TCL_CMD_DECL(OpencvGoodFeaturesToTrack);
TCL_CMD_DECL(OpencvCornerHarris);

// Utility functions
namespace OpenCVUtils {
    // Convert TCL list to cv::Point
    cv::Point GetPointFromList(Tcl_Interp* interp, Tcl_Obj* listObj);
    
    // Convert cv::Point to TCL list
    Tcl_Obj* CreatePointList(Tcl_Interp* interp, const cv::Point& point);
    
    // Convert TCL list to cv::Size
    cv::Size GetSizeFromList(Tcl_Interp* interp, Tcl_Obj* listObj);
    
    // Convert cv::Size to TCL list
    Tcl_Obj* CreateSizeList(Tcl_Interp* interp, const cv::Size& size);
    
    // Convert TCL list to cv::Scalar
    cv::Scalar GetScalarFromList(Tcl_Interp* interp, Tcl_Obj* listObj);
    
    // Convert cv::Scalar to TCL list
    Tcl_Obj* CreateScalarList(Tcl_Interp* interp, const cv::Scalar& scalar);
    
    // Get OpenCV data from TCL interp
    OpenCVData* GetOpenCVData(Tcl_Interp* interp);
    
    // Initialize OpenCV data
    void InitOpenCVData(Tcl_Interp* interp);
    
    // Cleanup OpenCV data
    void CleanupOpenCVData(Tcl_Interp* interp);
}

// Extension initialization function
extern "C" {
    int Opencv_Init(Tcl_Interp* interp);
    int Opencv_SafeInit(Tcl_Interp* interp);
}

extern "C" DLLEXPORT void RegisterFaceCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterTextCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterTrackingCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterArucoCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterBgsegmCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterBioinspiredCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterOptflowCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterSaliencyCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterStereoCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterStructuredLightCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterSurfaceMatchingCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterPlotCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterGapiCommands(Tcl_Interp* interp);

#endif // OPENCV_TCL_H 