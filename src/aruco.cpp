#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/aruco.hpp>
#include <unordered_map>
#include <string>

using namespace cv;
using namespace cv::aruco;

// Handle management for dictionaries, detectors, boards, etc.
static std::unordered_map<std::string, Ptr<Dictionary>> dict_handles;
static std::unordered_map<std::string, Ptr<GridBoard>> board_handles;
static int dict_counter = 0, board_counter = 0;

// Registration function for aruco commands
extern "C" DLLEXPORT void RegisterArucoCommands(Tcl_Interp* interp) {
    // Example: Tcl_CreateObjCommand(interp, "opencv::aruco::getPredefinedDictionary", OpencvArucoGetPredefinedDictionary_Cmd, nullptr, nullptr);
} 