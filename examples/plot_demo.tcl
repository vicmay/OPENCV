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
    opencv::core::matSet -mat $xmat -row $i -col 0 -value [lindex $xdata $i]
    opencv::core::matSet -mat $ymat -row $i -col 0 -value [lindex $ydata $i]
}

# Print Mat info for debugging
puts "xmat info: [opencv::core::matInfo -mat $xmat]"
puts "ymat info: [opencv::core::matInfo -mat $ymat]"

# Print first 5 values for sanity check
for {set i 0} {$i < 5} {incr i} {
    set xv [opencv::core::matAt -mat $xmat -row $i -col 0 -channel 0]
    set yv [opencv::core::matAt -mat $ymat -row $i -col 0 -channel 0]
    puts "xmat($i,0): $xv   ymat($i,0): $yv"
}

# Create the plot
set plot [opencv::plot::createPlot2d -x $xmat -y $ymat]

# Customize appearance
opencv::plot::plot2dSet -handle $plot -plotLineColor {255 0 0} -plotLineWidth 2 -showGrid 1 -plotBackgroundColor {255 255 255}

# Render the plot to an image
set plotimg [opencv::plot::plot2dRender -handle $plot]

# Show the plot
opencv::highgui::imshow -windowName "Sine Wave Plot" -mat $plotimg
opencv::highgui::waitKey -delay 0 
