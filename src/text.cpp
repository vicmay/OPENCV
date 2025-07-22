#include "opencv_tcl.h"
#include <tcl.h>
#include <opencv2/text.hpp>
#include <unordered_map>
#include <string>

// Skeleton for OpenCV text module TCL bindings
// Handle management for ERFilter, OCR, and other text objects will be added here

// Registration function for text commands
extern "C" DLLEXPORT void RegisterTextCommands(Tcl_Interp* interp) {
    // Example: Tcl_CreateObjCommand(interp, "opencv::text::createERFilterNM1", OpencvTextCreateERFilterNM1_Cmd, nullptr, nullptr);
} 