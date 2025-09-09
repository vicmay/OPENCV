#include <tcl.h>
#include <vector>
#include <string>

// Forward declarations for registration functions from each module
extern void RegisterCoreCommands(Tcl_Interp* interp);
extern void RegisterImgprocCommands(Tcl_Interp* interp);
extern void RegisterImgcodecsCommands(Tcl_Interp* interp);
extern void RegisterHighguiCommands(Tcl_Interp* interp);
extern void RegisterVideoioCommands(Tcl_Interp* interp);
extern void RegisterDrawingCommands(Tcl_Interp* interp);
extern void RegisterFeatureDetectionCommands(Tcl_Interp* interp);
extern void RegisterCalib3dCommands(Tcl_Interp* interp);
extern void RegisterObjdetectCommands(Tcl_Interp* interp);
extern void RegisterMlCommands(Tcl_Interp* interp);
extern void RegisterFlannCommands(Tcl_Interp* interp);
extern void RegisterPhotoCommands(Tcl_Interp* interp);
extern void RegisterStitchingCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterDnnCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterXimgprocCommands(Tcl_Interp* interp);
extern "C" DLLEXPORT void RegisterXphotoCommands(Tcl_Interp* interp);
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
extern "C" DLLEXPORT void RegisterXfeatures2dCommands(Tcl_Interp* interp);

extern "C" int DLLEXPORT Opencv_Init(Tcl_Interp* interp) {
    if (Tcl_InitStubs(interp, "8.6", 0) == nullptr) return TCL_ERROR;
    Tcl_Namespace* ns = Tcl_CreateNamespace(interp, "opencv", nullptr, nullptr);
    if (!ns) return TCL_ERROR;
    // Register all module commands
    RegisterCoreCommands(interp);
    RegisterImgprocCommands(interp);
    RegisterImgcodecsCommands(interp);
    RegisterHighguiCommands(interp);
    RegisterVideoioCommands(interp);
    RegisterDrawingCommands(interp);
    RegisterFeatureDetectionCommands(interp);
    RegisterCalib3dCommands(interp);
    RegisterObjdetectCommands(interp);
    RegisterMlCommands(interp);
    RegisterFlannCommands(interp);
    RegisterPhotoCommands(interp);
    RegisterStitchingCommands(interp);
    RegisterDnnCommands(interp);
    RegisterXimgprocCommands(interp);
    RegisterXphotoCommands(interp);
    RegisterFaceCommands(interp);
    RegisterTextCommands(interp);
    RegisterTrackingCommands(interp);
    RegisterArucoCommands(interp);
    RegisterBgsegmCommands(interp);
    RegisterBioinspiredCommands(interp);
    RegisterOptflowCommands(interp);
    RegisterSaliencyCommands(interp);
    RegisterStereoCommands(interp);
    RegisterStructuredLightCommands(interp);
    RegisterSurfaceMatchingCommands(interp);
    RegisterPlotCommands(interp);
    RegisterGapiCommands(interp);
    RegisterXfeatures2dCommands(interp);
    Tcl_PkgProvide(interp, "opencv", "0.1");
    return TCL_OK;
}

// Safe initialization function
extern "C" int Opencv_SafeInit(Tcl_Interp* interp) {
    return Opencv_Init(interp);
}

// Cleanup function
extern "C" void Opencv_Exit(ClientData clientData) {
    // This function is called when the extension is unloaded
    // Cleanup is handled by TCL's interp deletion
} 