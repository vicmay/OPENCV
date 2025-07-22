# Example: Plotting data with OpenCV plot module in TCL

load ./opencv.so
source ../tcl/opencv.tcl

# Generate some data (e.g., a sine wave)
set n 200
set ydata {}
set xdata {}
for {set i 0} {$i < $n} {incr i} {
    set x [expr {0.05 * $i}]
    lappend xdata $x
    lappend ydata [expr {sin($x) * 50 + 100}]
}

# Create OpenCV matrices for x and y using named arguments
set xmat [opencv::core::matCreate -rows $n -cols 1 -type $opencv::CV_64FC1]
set ymat [opencv::core::matCreate -rows $n -cols 1 -type $opencv::CV_64FC1]
for {set i 0} {$i < $n} {incr i} {
    opencv::core::matSet $xmat $i 0 [lindex $xdata $i]
    opencv::core::matSet $ymat $i 0 [lindex $ydata $i]
}

# Create the plot
set plot [opencv::plot::createPlot2d -x $xmat -y $ymat]

# Customize appearance
opencv::plot::plot2dSet -handle $plot -plotLineColor {255 0 0} -plotLineWidth 2 -showGrid 1 -plotBackgroundColor {255 255 255}

# Render the plot to an image
set plotimg [opencv::plot::plot2dRender -handle $plot]

# Show the plot
opencv::imshow "Sine Wave Plot" $plotimg
opencv::waitKey 0 
