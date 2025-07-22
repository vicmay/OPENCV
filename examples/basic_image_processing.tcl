#!/usr/bin/env tclsh

;# Basic Image Processing Example
;# Demonstrates loading, processing, and displaying images

#package require opencv
load ./opencv.so

;# Check if image file is provided
if {$argc < 1} {
    puts "Usage: $argv0 <image_file>"
    exit 1
}

set image_file [lindex $argv 0]

;# Load the image
puts "Loading image: $image_file"
set img [opencv::imRead $image_file]

if {$img eq ""} {
    puts "Error: Could not load image $image_file"
    exit 1
}

puts "Image loaded successfully"

;# Convert to grayscale
puts "Converting to grayscale..."
set gray [opencv::cvtColor $img $opencv::COLOR_BGR2GRAY]

;# Apply Gaussian blur
puts "Applying Gaussian blur..."
set blurred [opencv::gaussianBlur $gray 15 15 2.0]

;# Apply Canny edge detection
puts "Detecting edges..."
set edges [opencv::canny $blurred 50 150]

;# Display original image
opencv::imShow "Original Image" $img

;# Display grayscale image
opencv::imShow "Grayscale Image" $gray

;# Display blurred image
opencv::imShow "Blurred Image" $blurred

;# Display edge detection result
opencv::imShow "Edge Detection" $edges

;# Save processed images
opencv::imWrite "output_gray.jpg" $gray
opencv::imWrite "output_blurred.jpg" $blurred
opencv::imWrite "output_edges.jpg" $edges

puts "Processed images saved as:"
puts "  - output_gray.jpg"
puts "  - output_blurred.jpg"
puts "  - output_edges.jpg"

puts "Press any key to close windows..."
opencv::waitKey 0

;# Clean up
opencv::destroyAllWindows 
