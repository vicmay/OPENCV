# OpenCV Tcl Optflow Module

This document describes the Tcl commands available in the `::opencv::optflow` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createDualTVL1 | Create DualTVL1 optical flow handle | none | Returns handle |
| createDeepFlow | Create DeepFlow optical flow handle | none | Returns handle |
| createPCAFlow | Create PCAFlow optical flow handle | none | Returns handle |
| createDenseRLOF | Create DenseRLOF optical flow handle | none | Returns handle |
| createSimpleFlow | Create SimpleFlow optical flow handle | none | Returns handle |
| createSparseRLOF | Create SparseRLOF optical flow handle | none | Returns handle |
| createSparseToDense | Create SparseToDense optical flow handle | none | Returns handle |
| info | Module info (skeleton) | none | Returns error (skeleton only) |

## Usage Examples

```tcl
# Create a DualTVL1 optical flow handle
set flow [::opencv::optflow::createDualTVL1]
```

See the test script `tests/test_opencv_optflow.tcl` for more usage patterns and error handling examples. 