# OpenCV Tcl Plot Module

This document describes the Tcl commands available in the `::opencv::plot` namespace, their usage, and argument structure.

## Command List

| Command | Description | Arguments | Notes |
|---|---|---|---|
| createPlot2d | Create a 2D plot | -y <mat> [-x <mat>] | Returns handle |
| plot2dSet | Set plot properties | -handle <handle> [property value ...] | |
| plot2dRender | Render plot to image | -handle <handle> | Returns mat handle |

## Usage Examples

```tcl
# Create a plot
set plot [::opencv::plot::createPlot2d -y $y]

# Set plot properties
::opencv::plot::plot2dSet -handle $plot -minX 0 -maxX 10

# Render plot
set img [::opencv::plot::plot2dRender -handle $plot]
```

See the test script `tests/test_opencv_plot.tcl` for more usage patterns and error handling examples. 