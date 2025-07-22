# OpenCV Tcl Photo Module

This document describes the Tcl commands available in the `::opencv::photo` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| fastNlMeansDenoising | Denoise single-channel image | src <mat> h <float> ?templateWindowSize <int>? ?searchWindowSize <int>? | Returns matrix |
| fastNlMeansDenoisingColored | Denoise color image | src <mat> h <float> hColor <float> ?templateWindowSize <int>? ?searchWindowSize <int>? | Returns matrix |
| fastNlMeansDenoisingMulti | Denoise sequence of images | srcImgs <list> imgToDenoiseIndex <int> temporalWindowSize <int> h <float> ?templateWindowSize <int>? ?searchWindowSize <int>? | Returns matrix |
| fastNlMeansDenoisingColoredMulti | Denoise color sequence | srcImgs <list> imgToDenoiseIndex <int> temporalWindowSize <int> h <float> hColor <float> ?templateWindowSize <int>? ?searchWindowSize <int>? | Returns matrix |
| denoiseTvl1 | TV-L1 denoising | srcImgs <list> ?lambda <float>? ?niters <int>? | Returns matrix |
| inpaint | Inpaint image | src <mat> inpaintMask <mat> inpaintRadius <float> flags <int> | Returns matrix |
| seamlessClone | Seamless cloning | src <mat> dst <mat> mask <mat> center <point> flags <int> | Returns matrix |
| colorChange | Change color in region | src <mat> mask <mat> ?red_mul <float>? ?green_mul <float>? ?blue_mul <float>? | Returns matrix |
| illuminationChange | Change illumination in region | src <mat> mask <mat> ?alpha <float>? ?beta <float>? | Returns matrix |
| textureFlattening | Flatten texture in region | src <mat> mask <mat> ?low_threshold <float>? ?high_threshold <float>? | Returns matrix |
| pencilSketch | Pencil sketch effect | src <mat> ?sigma_s <float>? ?sigma_r <float>? ?shade_factor <float>? | Returns {gray color} |
| stylization | Stylization effect | src <mat> ?sigma_s <float>? ?sigma_r <float>? | Returns matrix |
| decolor | Decolorize image | src <mat> | Returns {grayscale color_boost} |
| detailEnhance | Detail enhancement | src <mat> ?sigma_s <float>? ?sigma_r <float>? | Returns matrix |
| edgePreservingFilter | Edge preserving filter | src <mat> ?flags <int>? ?sigma_s <float>? ?sigma_r <float>? | Returns matrix |
| createMergeDebevec | Create MergeDebevec handle | none | Returns handle |
| mergeDebevecProcess | Process HDR merge | debevec_handle <handle> images <list> times <list> response <mat> | Returns matrix |
| destroyMergeDebevec | Destroy MergeDebevec handle | debevec_handle <handle> | |
| createMergeRobertson | Create MergeRobertson handle | none | Returns handle |
| mergeRobertsonProcess | Process HDR merge | robertson_handle <handle> images <list> times <list> response <mat> | Returns matrix |
| destroyMergeRobertson | Destroy MergeRobertson handle | robertson_handle <handle> | |
| createTonemap | Create Tonemap handle | ?gamma <float>? | Returns handle |
| tonemapProcess | Tonemap process | tonemap_handle <handle> src <mat> | Returns matrix |
| destroyTonemap | Destroy Tonemap handle | tonemap_handle <handle> | |
| createTonemapDrago | Create TonemapDrago handle | ?gamma <float>? ?saturation <float>? ?bias <float>? | Returns handle |
| tonemapDragoProcess | TonemapDrago process | tonemapdrago_handle <handle> src <mat> | Returns matrix |
| destroyTonemapDrago | Destroy TonemapDrago handle | tonemapdrago_handle <handle> | |
| createTonemapMantiuk | Create TonemapMantiuk handle | ?gamma <float>? ?scale <float>? ?saturation <float>? | Returns handle |
| tonemapMantiukProcess | TonemapMantiuk process | tonemapmantiuk_handle <handle> src <mat> | Returns matrix |
| destroyTonemapMantiuk | Destroy TonemapMantiuk handle | tonemapmantiuk_handle <handle> | |
| createTonemapReinhard | Create TonemapReinhard handle | ?gamma <float>? ?intensity <float>? ?light_adapt <float>? ?color_adapt <float>? | Returns handle |
| tonemapReinhardProcess | TonemapReinhard process | tonemapreinhard_handle <handle> src <mat> | Returns matrix |
| destroyTonemapReinhard | Destroy TonemapReinhard handle | tonemapreinhard_handle <handle> | |
| createAlignMTB | Create AlignMTB handle | none | Returns handle |
| alignMTBProcess | Align images | alignmtb_handle <handle> images <list> | Returns list of matrices |
| destroyAlignMTB | Destroy AlignMTB handle | alignmtb_handle <handle> | |
| createCalibrateDebevec | Create CalibrateDebevec handle | none | Returns handle |
| calibrateDebevecProcess | Calibrate HDR | calibratedebevec_handle <handle> images <list> times <list> | Returns matrix |
| destroyCalibrateDebevec | Destroy CalibrateDebevec handle | calibratedebevec_handle <handle> | |
| createCalibrateRobertson | Create CalibrateRobertson handle | none | Returns handle |
| calibrateRobertsonProcess | Calibrate HDR | calibraterobertson_handle <handle> images <list> times <list> | Returns matrix |
| destroyCalibrateRobertson | Destroy CalibrateRobertson handle | calibraterobertson_handle <handle> | |
| createMergeMertens | Not implemented | | Returns error |
| mergeMertensProcess | Not implemented | | Returns error |
| destroyMergeMertens | Not implemented | | Returns error |

## Usage Examples

```tcl
# Denoise a single-channel image
set out [::opencv::photo::fastNlMeansDenoising $mat 3.0]

# Inpaint an image
set out [::opencv::photo::inpaint $mat $mask 3.0 1]

# Create and use a Tonemap handle
set tmap [::opencv::photo::createTonemap]
set out [::opencv::photo::tonemapProcess $tmap $mat]
::opencv::photo::destroyTonemap $tmap
```

See the test script `tests/test_opencv_photo.tcl` for more usage patterns and error handling examples. 