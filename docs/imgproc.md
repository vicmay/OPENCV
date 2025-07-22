# OpenCV Tcl Imgproc Module

This document describes the Tcl commands available in the `::opencv::imgproc` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| blur | Blur an image | -src <handle> -ksizeX <int> -ksizeY <int> | Returns mat handle |
| GaussianBlur | Gaussian blur | -src <handle> -ksizeX <int> -ksizeY <int> -sigmaX <float> | Returns mat handle |
| medianBlur | Median blur | -src <handle> -ksize <int> | Returns mat handle |
| erode | Erode image | -src <handle> -kernel <handle> | Returns mat handle |
| dilate | Dilate image | -src <handle> -kernel <handle> | Returns mat handle |
| morphologyEx | Morphological operation | -src <handle> -op <int> -kernel <handle> | Returns mat handle |
| threshold | Threshold image | -src <handle> -thresh <float> -maxval <float> | Returns mat handle |
| adaptiveThreshold | Adaptive threshold | -src <handle> -maxValue <float> -adaptiveMethod <int> -thresholdType <int> -blockSize <int> -C <float> | Returns mat handle |
| Canny | Canny edge detector | -src <handle> -threshold1 <float> -threshold2 <float> | Returns mat handle |
| Sobel | Sobel operator | -src <handle> -ddepth <int> -dx <int> -dy <int> | Returns mat handle |
| Laplacian | Laplacian operator | -src <handle> -ddepth <int> | Returns mat handle |
| Scharr | Scharr operator | -src <handle> -ddepth <int> -dx <int> -dy <int> | Returns mat handle |
| equalizeHist | Histogram equalization | -src <handle> | Returns mat handle |
| cvtColor | Color conversion | -src <handle> -code <int> | Returns mat handle |
| resize | Resize image | -src <handle> -dsize <list> | Returns mat handle |
| warpAffine | Affine transform | -src <handle> -M <handle> -dsize <list> | Returns mat handle |
| warpPerspective | Perspective transform | -src <handle> -M <handle> -dsize <list> | Returns mat handle |
| getAffineTransform | Get affine transform | -src <list> -dst <list> | Returns mat handle |
| getPerspectiveTransform | Get perspective transform | -src <list> -dst <list> | Returns mat handle |
| getRotationMatrix2D | Get rotation matrix | -center <list> -angle <float> -scale <float> | Returns mat handle |
| Remap | Not implemented | | Returns error |
| Filter2D | Not implemented | | Returns error |
| SepFilter2D | Not implemented | | Returns error |
| BoxFilter | Not implemented | | Returns error |
| BilateralFilter | Not implemented | | Returns error |
| PyrUp | Not implemented | | Returns error |
| PyrDown | Not implemented | | Returns error |
| FindContours | Not implemented | | Returns error |
| Moments | Not implemented | | Returns error |
| HoughLines | Not implemented | | Returns error |
| MatchTemplate | Not implemented | | Returns error |
| ConnectedComponents | Not implemented | | Returns error |
| DrawContours | Not implemented | | Returns error |
| ApproxPolyDP | Not implemented | | Returns error |
| ArcLength | Not implemented | | Returns error |
| BoundingRect | Not implemented | | Returns error |
| HuMoments | Not implemented | | Returns error |
| MinEnclosingCircle | Not implemented | | Returns error |
| FitEllipse | Not implemented | | Returns error |
| HoughCircles | Not implemented | | Returns error |
| FitLine | Not implemented | | Returns error |
| ConvexHull | Not implemented | | Returns error |
| HoughLinesP | Not implemented | | Returns error |
| PointPolygonTest | Not implemented | | Returns error |
| ConnectedComponentsWithStats | Not implemented | | Returns error |
| FindNonZero | Not implemented | | Returns error |
| GrabCut | Not implemented | | Returns error |
| FloodFill | Not implemented | | Returns error |
| ConvexityDefects | Not implemented | | Returns error |

## Usage Examples

```tcl
# Blur an image
set blurred [::opencv::imgproc::blur -src $mat -ksizeX 3 -ksizeY 3]

# Canny edge detection
set edges [::opencv::imgproc::Canny -src $mat -threshold1 50 -threshold2 150]
```

See the test script `tests/test_opencv_imgproc.tcl` for more usage patterns and error handling examples. 