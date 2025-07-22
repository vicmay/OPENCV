# OpenCV Tcl FLANN Module

This document describes the Tcl commands available in the `::opencv::flann` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createIndex | Create a FLANN index handle | -dataset <mat> | Returns handle |
| knnSearch | KNN search using FLANN index | -flann_handle <handle> -query <mat> -k <int> | Returns {indices dists} |
| radiusSearch | Radius search using FLANN index | -flann_handle <handle> -query <mat> -radius <float> -maxResults <int> | Returns {indices dists} |
| saveIndex | Save FLANN index to file | -flann_handle <handle> -filename <string> | |
| loadIndex | Load FLANN index from file | -filename <string> -dataset <mat> | Returns handle |
| releaseIndex | Release FLANN index handle | -flann_handle <handle> | |

## Usage Examples

```tcl
# Create a FLANN index
set idx [::opencv::flann::createIndex -dataset $mat]

# Perform a KNN search
set result [::opencv::flann::knnSearch -flann_handle $idx -query $queryMat -k 3]
set indices [lindex $result 0]
set dists [lindex $result 1]

# Save the index
::opencv::flann::saveIndex -flann_handle $idx -filename "index.dat"

# Release the index
::opencv::flann::releaseIndex -flann_handle $idx
```

See the test script `tests/test_opencv_flann.tcl` for more usage patterns and error handling examples. 