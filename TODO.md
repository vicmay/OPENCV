# OpenCV TCL Binding TODO

**All bindings must use camelCase and named/non-positional parameters.**

## Core OpenCV Modules

- [x] core        - Matrix ops, math, basic ops
- [x] imgproc     - Image processing (blur, morphology, etc.)
- [x] imgcodecs   - Image file I/O (imread, imwrite)
- [x] highgui     - GUI display (imshow, waitKey, etc.)
- [x] videoio     - Video/camera I/O (VideoCapture, VideoWriter)
- [x] drawing     - Drawing functions (line, rectangle, putText, etc.)
- [x] features2d  - Feature detection/matching (SIFT, ORB, etc.)
- [x] calib3d     - Camera calibration, 3D, stereo
- [x] objdetect   - Object detection (Haar, HOG, QR, etc.)
- [x] ml          - Machine learning (SVM, KNN, etc.)
- [x] flann       - Nearest neighbor search
- [x] photo       - Computational photography (denoise, HDR, etc.)
- [x] stitching   - Image stitching (panorama)
- [x] dnn         - Deep neural networks
- [skeleton] gapi        - Graph API

## Contrib/Extra Modules (optional)
- [ ] xfeatures2d     - Extra 2D features (SURF, etc.)
- [x] ximgproc        - Extra image processing (all available functions for OpenCV 4.6.0 fully implemented; unavailable features are commented in code)
- [x] xphoto (all available functions for OpenCV 4.6.0 fully implemented; unavailable features are commented in code)
- [x] face  - Face recognition/analysis (all public OpenCV 4.6.0 face module functions exposed to TCL)
- [x] text  - Text detection/OCR (all public OpenCV 4.6.0 text module functions exposed to TCL)
- [x] tracking  - Advanced tracking (all public OpenCV 4.6.0 tracking module functions exposed to TCL)
- [x] aruco  - Marker detection (all public OpenCV 4.6.0 aruco module functions exposed to TCL)
- [x] bgsegm  - Background segmentation (all public OpenCV 4.6.0 bgsegm module functions exposed to TCL; unavailable features are commented in code)
- [x] bioinspired  - Bio-inspired vision (all public OpenCV 4.6.0 bioinspired module functions exposed to TCL; unavailable features are commented in code)
- [x] optflow  - Advanced optical flow (all public OpenCV 4.6.0 optflow module functions exposed to TCL; unavailable features are commented in code)
- [x] saliency  - Visual saliency (all public OpenCV 4.6.0 saliency module functions exposed to TCL; unavailable features are commented in code)
- [x] stereo  - Advanced stereo vision (all public OpenCV 4.6.0 stereo module functions exposed to TCL)
- [x] structured_light- Structured light 3D (all public OpenCV 4.6.0 structured_light module functions exposed to TCL)
- [x] surface_matching- 3D surface matching (all public OpenCV 4.6.0 surface_matching module functions exposed to TCL)
- [in progress] plot            - Plotting (skeleton and registration in progress)

---

**Legend:**
- [x] = Implemented and committed
- [ ] = Not yet implemented
- (notes) = Partial or planned

Update this file as modules/functions are added or completed. 