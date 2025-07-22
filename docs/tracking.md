# OpenCV Tcl Tracking Module

This document describes the Tcl commands available in the `::opencv::tracking` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createKCF | Create KCF tracker handle | none | Returns handle |
| createMIL | Create MIL tracker handle | none | Returns handle |
| createCSRT | Create CSRT tracker handle | none | Returns handle |
| createKalman | Create Kalman filter handle | none | Returns handle |
| bgsubCreateMOG2 | Create background subtractor (MOG2) handle | none | Returns handle |

## Usage Examples

```tcl
# Create a KCF tracker
set tracker [::opencv::tracking::createKCF]

# Create a Kalman filter
set kalman [::opencv::tracking::createKalman]
```

See the test script `tests/test_opencv_tracking.tcl` for more usage patterns and error handling examples. 