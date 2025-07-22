# OpenCV Tcl Xphoto Module

This document describes the Tcl commands available in the `::opencv::xphoto` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| bm3dDenoising | BM3D image denoising | src dst [options] | See OpenCV docs for options |
| dctDenoising | DCT image denoising | src dst sigma [-psize <int>] | |
| inpaint | Inpainting | src mask dst -algorithmType <int> | |
| oilPainting | Oil painting effect | src dst size dynRatio | |
| applyChannelGains | Apply channel gains | src dst gainB gainG gainR | |
| createSimpleWB | Create SimpleWB handle | none | Returns handle |
| createGrayworldWB | Create GrayworldWB handle | none | Returns handle |
| createLearningBasedWB | Create LearningBasedWB handle | none | Returns handle |
| whiteBalancerBalanceWhite | Balance white | handle src | Returns mat |
| tonemapDurandProcess | Tonemap Durand process | handle src | Returns mat |

## Usage Examples

```tcl
# Create a white balancer
set wb [::opencv::xphoto::createSimpleWB]

# Balance white
set balanced [::opencv::xphoto::whiteBalancerBalanceWhite $wb $mat]
```

See the test script `tests/test_opencv_xphoto.tcl` for more usage patterns and error handling examples. 