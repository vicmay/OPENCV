#!/usr/bin/env tclsh

;# Drawing Demo Example
;# Demonstrates drawing various geometric shapes and text on images

#package require opencv
load ./opencv.so
source ../tcl/opencv.tcl

;# Create a blank image
set width 800
set height 600
set img [opencv::matCreate $height $width $opencv::CV_8UC3 "drawing_canvas"]

puts "Created blank canvas: ${width}x${height}"

;# Draw some lines
puts "Drawing lines..."
set img [opencv::line $img [list 50 50] [list 750 50] [list 255 0 0]] ;# Blue line
set img [opencv::line $img [list 50 50] [list 50 550] [list 0 255 0]] ;# Green line
set img [opencv::line $img [list 50 550] [list 750 550] [list 0 0 255]] ;# Red line
set img [opencv::line $img [list 750 50] [list 750 550] [list 255 255 0]] ;# Cyan line

;# Draw rectangles
puts "Drawing rectangles..."
set img [opencv::rectangle $img [list 100 100] [list 200 200] [list 255 0 255]] ;# Magenta
set img [opencv::rectangle $img [list 300 100] [list 400 200] [list 0 255 255]] ;# Yellow
set img [opencv::rectangle $img [list 500 100] [list 600 200] [list 128 128 128]] ;# Gray

;# Draw circles
puts "Drawing circles..."
set img [opencv::circle $img [list 150 350] 50 [list 255 128 0]] ;# Orange
set img [opencv::circle $img [list 350 350] 75 [list 128 0 255]] ;# Purple
set img [opencv::circle $img [list 550 350] 100 [list 0 128 255]] ;# Light blue

;# Draw text
puts "Drawing text..."
set img [opencv::putText $img "OpenCV TCL Bindings" [list 200 500] [list 255 255 255]] ;# White
set img [opencv::putText $img "Drawing Demo" [list 300 530] [list 0 255 255]] ;# Yellow

;# Add some labels
set img [opencv::putText $img "Lines" [list 50 30] [list 255 255 255]]
set img [opencv::putText $img "Rectangles" [list 100 80] [list 255 255 255]]
set img [opencv::putText $img "Circles" [list 100 280] [list 255 255 255]]

;# Display the result
opencv::imShow "Drawing Demo" $img

;# Save the image
opencv::imWrite "drawing_demo.jpg" $img
puts "Drawing demo saved as: drawing_demo.jpg"

;# Create another image with more complex patterns
puts "Creating pattern image..."
set pattern [opencv::matCreate 400 400 $opencv::CV_8UC3 "pattern"]

;# Draw a grid pattern
for {set i 0} {$i < 400} {incr i 20} {
    set pattern [opencv::line $pattern [list $i 0] [list $i 400] [list 64 64 64]]
    set pattern [opencv::line $pattern [list 0 $i] [list 400 $i] [list 64 64 64]]
}

;# Draw circles in a spiral pattern
set center 200
for {set i 0} {$i < 360} {incr i 30} {
    set angle [expr {$i * 3.14159 / 180.0}]
    set radius [expr {50 + $i * 0.5}]
    set x [expr {$center + int($radius * cos($angle))}]
    set y [expr {$center + int($radius * sin($angle))}]
    set color [list [expr {128 + 127 * cos($angle)}] [expr {128 + 127 * sin($angle)}] [expr {128 + 127 * cos($angle + 1.57)}]]
    set pattern [opencv::circle $pattern [list $x $y] 5 $color]
}

;# Display pattern
opencv::imShow "Pattern" $pattern

;# Save pattern
opencv::imWrite "pattern.jpg" $pattern
puts "Pattern saved as: pattern.jpg"

puts "Press any key to close windows..."
opencv::waitKey 0

;# Clean up
opencv::destroyAllWindows 
