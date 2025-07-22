# OpenCV Tcl DNN Module

This document describes the Tcl commands available in the `::opencv::dnn` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| readNet | Load a model | -model <path> [-config <path>] [-framework <str>] | Returns net handle |
| setInput | Set input blob | -net <handle> -blob <mat> | |
| forward | Run forward pass | -net <handle> [-outputName <str>] | Returns mat |
| getLayerNames | Get layer names | -net <handle> | Returns list |
| getUnconnectedOutLayers | Get unconnected out layers | -net <handle> | Returns list |
| setPreferableBackend | Set backend | -net <handle> -backendId <int> | |
| setPreferableTarget | Set target | -net <handle> -targetId <int> | |
| blobFromImage | Create blob from image | -image <mat> [options] | Returns mat |
| blobFromImages | Create blob from images | -images <list of mat> [options] | Returns mat |
| readNetFromCaffe | Load Caffe model | -prototxt <path> [-caffemodel <path>] | Returns net handle |
| readNetFromTensorflow | Load Tensorflow model | -model <path> [-config <path>] | Returns net handle |
| readNetFromONNX | Load ONNX model | -onnx <path> | Returns net handle |
| readNetFromDarknet | Load Darknet model | -cfg <path> [-weights <path>] | Returns net handle |
| getLayer | Get layer by id | -net <handle> -layerId <int> | Returns layer info |
| getPerfProfile | Get performance profile | -net <handle> | Returns tuple |
| setInputShape | Set input shape | -net <handle> -inputShape <list> | |
| setHalideScheduler | Set Halide scheduler | -net <handle> -scheduler <str> | |
| getParam | Get layer parameter | -net <handle> -layer <int> -paramId <int> | Returns param |
| setParam | Set layer parameter | -net <handle> -layer <int> -paramId <int> -param <value> | |
| getFLOPS | Get FLOPS | -net <handle> | Returns float |
| netEmpty | Check if net is empty | -net <handle> | Returns bool |
| netDump | Dump net info | -net <handle> | Returns string |

## Usage Examples

```tcl
# Load a model
set net [::opencv::dnn::readNet -model "model.onnx"]

# Set input
::opencv::dnn::setInput -net $net -blob $blob

# Run forward pass
set output [::opencv::dnn::forward -net $net]
```

See the test script `tests/test_opencv_dnn.tcl` for more usage patterns and error handling examples. 