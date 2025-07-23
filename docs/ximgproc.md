# OpenCV Tcl XIMGPROC Module

This document describes the Tcl commands available in the `::opencv::ximgproc` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| version | Get OpenCV version | none | Returns string |
| niBlackThreshold | Niblack thresholding | -src <mat> -maxValue <double> -type <int> -blockSize <int> -k <double> ?-binarizationMethod <int>? ?-r <double>? | Returns mat |
| thinning | Morphological thinning | -src <mat> ?-thinningType <int>? | Returns mat |
| anisotropicDiffusion | Anisotropic diffusion | -src <mat> -alpha <float> -K <float> -niters <int> | Returns mat |
| dtFilter | Domain transform filter | -guide <mat> -src <mat> -sigmaSpatial <double> -sigmaColor <double> ?-mode <int>? ?-numIters <int>? | Returns mat |
| guidedFilter | Guided filter | -guide <mat> -src <mat> -radius <int> -eps <double> ?-dDepth <int>? | Returns mat |
| amFilter | Adaptive manifold filter | -joint <mat> -src <mat> -sigmaS <double> -sigmaR <double> ?-adjustOutliers <bool>? | Returns mat |
| jointBilateralFilter | Joint bilateral filter | -joint <mat> -src <mat> -d <int> -sigmaColor <double> -sigmaSpace <double> ?-borderType <int>? | Returns mat |
| bilateralTextureFilter | Bilateral texture filter | -src <mat> ?-fr <int>? ?-numIter <int>? ?-sigmaAlpha <double>? ?-sigmaAvg <double>? | Returns mat |
| rollingGuidanceFilter | Rolling guidance filter | -src <mat> ?-d <int>? ?-sigmaColor <double>? ?-sigmaSpace <double>? ?-numOfIter <int>? ?-borderType <int>? | Returns mat |
| fastBilateralSolverFilter | Fast bilateral solver filter | -guide <mat> -src <mat> -confidence <mat> -sigmaSpatial <double> -sigmaLuma <double> -sigmaChroma <double> ?-lambda <double>? ?-numIter <int>? ?-maxTol <double>? | Returns mat |
| fastGlobalSmootherFilter | Fast global smoother filter | -guide <mat> -src <mat> -lambda <double> -sigmaColor <double> ?-lambdaAttenuation <double>? ?-numIter <int>? | Returns mat |
| l0Smooth | L0 smoothing | -src <mat> ?-lambda <double>? ?-kappa <double>? | Returns mat |
| weightedMedianFilter | Weighted median filter | -joint <mat> -src <mat> -r <int> ?-sigma <double>? ?-weightType <int>? ?-mask <mat>? | Returns mat |
| createSuperpixelSlic | Create SLIC superpixel handle | -image <mat> ?-algorithm <int>? ?-regionSize <int>? ?-ruler <float>? | Returns handle |
| superpixelSlicIterate | Iterate SLIC superpixels | -handle <string> ?-numIterations <int>? | |
| superpixelSlicGetLabels | Get SLIC labels | -handle <string> | Returns mat |
| superpixelSlicGetLabelContourMask | Get SLIC label contour mask | -handle <string> | Returns mat |
| superpixelSlicGetNumberOfSuperpixels | Get SLIC superpixel count | -handle <string> | Returns int |
| superpixelSlicEnforceLabelConnectivity | Enforce SLIC label connectivity | -handle <string> | |
| createSuperpixelLsc | Create LSC superpixel handle | -image <mat> ?-regionSize <int>? ?-ratio <double>? | Returns handle |
| superpixelLscIterate | Iterate LSC superpixels | -handle <string> ?-numIterations <int>? | |
| superpixelLscGetLabels | Get LSC labels | -handle <string> | Returns mat |
| superpixelLscGetLabelContourMask | Get LSC label contour mask | -handle <string> | Returns mat |
| superpixelLscGetNumberOfSuperpixels | Get LSC superpixel count | -handle <string> | Returns int |
| superpixelLscEnforceLabelConnectivity | Enforce LSC label connectivity | -handle <string> | |
| createSuperpixelSeeds | Create SEEDS superpixel handle | -imageWidth <int> -imageHeight <int> -imageChannels <int> -numSuperpixels <int> -numLevels <int> ?-prior <int>? ?-histogramBins <int>? ?-doubleStep <bool>? | Returns handle |
| superpixelSeedsIterate | Iterate SEEDS superpixels | -handle <string> -image <mat> ?-numIterations <int>? | |
| superpixelSeedsGetLabels | Get SEEDS labels | -handle <string> | Returns mat |
| superpixelSeedsGetLabelContourMask | Get SEEDS label contour mask | -handle <string> ?-thickLine <bool>? | Returns mat |
| superpixelSeedsGetNumberOfSuperpixels | Get SEEDS superpixel count | -handle <string> | Returns int |
| createEdgeBoxes | Create EdgeBoxes handle | (various params) | Returns handle |
| edgeBoxesGetBoundingBoxes | Get bounding boxes | -handle <string> -image <mat> | Returns list |
| edgeBoxesSetParams | Set EdgeBoxes parameter | -handle <string> -param <string> -value <double> | |
| edgeBoxesRelease | Release EdgeBoxes handle | -handle <string> | |
| createStructuredEdgeDetection | Create SED handle | -modelFilename <string> | Returns handle |
| structuredEdgeDetectionDetectEdges | Detect edges | -handle <string> -src <mat> | Returns mat |
| structuredEdgeDetectionComputeOrientation | Compute orientation | -handle <string> -src <mat> | Returns mat |
| structuredEdgeDetectionEdgesNms | Edges NMS | -handle <string> -edgeImage <mat> -orientationImage <mat> | Returns mat |
| structuredEdgeDetectionRelease | Release SED handle | -handle <string> | |
| createFastLineDetector | Create FLD handle | (various params) | Returns handle |
| fastLineDetectorDetect | Detect lines | -handle <string> -image <mat> | Returns list |
| fastLineDetectorDrawSegments | Draw line segments | -handle <string> -image <mat> -lines <list> ?-drawArrow <bool>? ?-lineColor <list>? ?-lineThickness <int>? | Returns mat |
| fastLineDetectorRelease | Release FLD handle | -handle <string> | |
| ridgeFilter | Ridge filter | -src <mat> ?-ddepth <int>? ?-dx <int>? ?-dy <int>? ?-ksize <int>? ?-outType <int>? ?-scale <double>? ?-delta <double>? | Returns mat |
| fourierDescriptors | Fourier descriptors | -contour <mat> ?-nbElt <int>? ?-nbFD <int>? | Returns mat |

## Usage Examples

```tcl
# Niblack thresholding
set out [::opencv::ximgproc::niBlackThreshold -src $img -maxValue 255 -type 0 -blockSize 7 -k 0.5]

# Morphological thinning
set thin [::opencv::ximgproc::thinning -src $img]

# Create SLIC superpixels
set slic [::opencv::ximgproc::createSuperpixelSlic -image $img]
::opencv::ximgproc::superpixelSlicIterate -handle $slic -numIterations 10
set labels [::opencv::ximgproc::superpixelSlicGetLabels -handle $slic]

# Create EdgeBoxes
set eb [::opencv::ximgproc::createEdgeBoxes ...]
::opencv::ximgproc::edgeBoxesSetParams -handle $eb -param alpha -value 0.65
::opencv::ximgproc::edgeBoxesRelease -handle $eb

# Structured edge detection
set sed [::opencv::ximgproc::createStructuredEdgeDetection -modelFilename "model.yml"]
set edges [::opencv::ximgproc::structuredEdgeDetectionDetectEdges -handle $sed -src $img]
::opencv::ximgproc::structuredEdgeDetectionRelease -handle $sed
``` 