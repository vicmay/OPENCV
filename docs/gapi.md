# OpenCV Tcl G-API Module

This document describes the Tcl commands available in the `::opencv::gapi` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createGraph | Create a new G-API graph | -inputs {in1 in2 ...} -outputs {out1 out2 ...} | Returns graph handle. Names optional (default: input/output) |
| destroyGraph | Destroy a G-API graph | -graph <handle> | |
| setBackend | Set backend for graph | -graph <handle> -backend <cpu|ocl> | |
| run | Run the graph | -graph <handle> -inputs {mat1 mat2 ...} | Returns list of output mat handles |
| addBlur | Add blur op | -graph <handle> -ksize <int> [-inputIndex <int>] [-outputIndex <int>] | |
| addGaussianBlur | Add Gaussian blur op | -graph <handle> -ksizeX <int> -ksizeY <int> -sigmaX <float> ?-sigmaY <float>? [-inputIndex <int>] [-outputIndex <int>] | |
| addMedianBlur | Add median blur op | -graph <handle> -ksize <int> [-inputIndex <int>] [-outputIndex <int>] | |
| addCvtColor | Add color conversion op | -graph <handle> -code <int> [-inputIndex <int>] [-outputIndex <int>] | |
| addResize | Add resize op | -graph <handle> -width <int> -height <int> ?-interpolation <int>? [-inputIndex <int>] [-outputIndex <int>] | |
| addThreshold | Add threshold op | -graph <handle> -thresh <float> -maxval <float> -type <int> [-inputIndex <int>] [-outputIndex <int>] | |
| addCanny | Add Canny op | -graph <handle> -threshold1 <float> -threshold2 <float> [-inputIndex <int>] [-outputIndex <int>] | |
| addErode | Add erode op | -graph <handle> -ksize <int> ?-iterations <int>? [-inputIndex <int>] [-outputIndex <int>] | |
| addDilate | Add dilate op | -graph <handle> -ksize <int> ?-iterations <int>? [-inputIndex <int>] [-outputIndex <int>] | |
| addMorphologyEx | Add morphologyEx op | -graph <handle> -op <int> -ksize <int> ?-iterations <int>? [-inputIndex <int>] [-outputIndex <int>] | |
| addSobel | Add Sobel op | -graph <handle> -dx <int> -dy <int> -ksize <int> ?-ddepth <int>? ?-scale <float>? ?-delta <float>? [-inputIndex <int>] [-outputIndex <int>] | |
| addLaplacian | Add Laplacian op | -graph <handle> -ksize <int> ?-ddepth <int>? ?-scale <float>? ?-delta <float>? [-inputIndex <int>] [-outputIndex <int>] | |
| addScharr | Add Scharr op | -graph <handle> -dx <int> -dy <int> ?-ddepth <int>? [-inputIndex <int>] [-outputIndex <int>] | |
| addEqualizeHist | Add equalizeHist op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addAdd | Add add op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addSubtract | Add subtract op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addMultiply | Add multiply op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addDivide | Add divide op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addAbsDiff | Add absdiff op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addBitwiseAnd | Add bitwise_and op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addBitwiseOr | Add bitwise_or op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addBitwiseXor | Add bitwise_xor op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| addBitwiseNot | Add bitwise_not op | -graph <handle> [-inputIndex <int>] [-outputIndex <int>] | |
| info | Get info about the G-API binding | none | |

## Usage Examples

### Simple single-input, single-output graph
```tcl
set graph [::opencv::gapi::createGraph]
::opencv::gapi::addBlur -graph $graph -ksize 5
set img [::opencv::imgcodecs::imread "lena.jpg"]
set out [lindex [::opencv::gapi::run -graph $graph -inputs [list $img]] 0]
::opencv::imgcodecs::imwrite "blurred.jpg" $out
```

### Multi-input, multi-output graph
```tcl
set graph [::opencv::gapi::createGraph -inputs {in1 in2} -outputs {out1 out2}]
::opencv::gapi::addBlur -graph $graph -ksize 5 -inputIndex 0
::opencv::gapi::addCvtColor -graph $graph -code 6 -inputIndex 1
set img1 [::opencv::imgcodecs::imread "lena.jpg"]
set img2 [::opencv::imgcodecs::imread "baboon.jpg"]
set outs [::opencv::gapi::run -graph $graph -inputs [list $img1 $img2]]
set out1 [lindex $outs 0]
set out2 [lindex $outs 1]
::opencv::imgcodecs::imwrite "blurred.jpg" $out1
::opencv::imgcodecs::imwrite "gray.jpg" $out2
```

### Advanced graph topology (branching)
```tcl
set graph [::opencv::gapi::createGraph -inputs {in1} -outputs {out1 out2}]
::opencv::gapi::addBlur -graph $graph -ksize 5 -inputIndex 0
::opencv::gapi::addCvtColor -graph $graph -code 6 -inputIndex 1
# The second op uses the output of the first op as its input
set img [::opencv::imgcodecs::imread "lena.jpg"]
set outs [::opencv::gapi::run -graph $graph -inputs [list $img]]
set out1 [lindex $outs 0]
set out2 [lindex $outs 1]
```

### Backend selection
```tcl
::opencv::gapi::setBackend -graph $graph -backend ocl
```

### Graph destruction
```tcl
::opencv::gapi::destroyGraph -graph $graph
```

See the test script `tests/test_opencv_gapi.tcl` for more usage patterns and error handling examples. 