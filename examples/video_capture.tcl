#!/usr/bin/env tclsh

;# Video Capture Example
;# Demonstrates reading from camera or video file and processing frames

#package require opencv
load ./opencv.so

;# Check command line arguments
if {$argc < 1} {
    puts "Usage: $argv0 <source>"
    puts "  source: camera device number (e.g., 0) or video file path"
    exit 1
}

set source [lindex $argv 0]

;# Try to parse as device number first
if {[string is integer $source]} {
    puts "Opening camera device: $source"
} else {
    puts "Opening video file: $source"
}

;# Create video capture
set cap [opencv::videoCaptureCreate $source "my_capture"]

if {$cap eq ""} {
    puts "Error: Could not open video source $source"
    exit 1
}

puts "Video capture created successfully"
puts "Press 'q' to quit, 's' to save current frame"

set frame_count 0
set saved_count 0

while {1} {
    ;# Read frame
    set frame [opencv::videoCaptureRead $cap]
    
    if {$frame eq ""} {
        puts "End of video stream"
        break
    }
    
    incr frame_count
    
    ;# Convert to grayscale for processing
    set gray [opencv::cvtColor $frame $opencv::COLOR_BGR2GRAY]
    
    ;# Apply some basic processing
    set blurred [opencv::gaussianBlur $gray 5 5]
    
    ;# Convert back to BGR for display
    set processed [opencv::cvtColor $blurred $opencv::COLOR_GRAY2BGR]
    
    ;# Add frame counter text
    set text "Frame: $frame_count"
    set org [list 10 30]
    set color [list 0 255 0]
    set processed [opencv::putText $processed $text $org $color]
    
    ;# Display original and processed frames
    opencv::imShow "Original" $frame
    opencv::imShow "Processed" $processed
    
    ;# Wait for key press
    set key [opencv::waitKey 30]
    
    ;# Handle key presses
    if {$key == 113} { ;# 'q' key
        puts "Quitting..."
        break
    } elseif {$key == 115} { ;# 's' key
        incr saved_count
        set filename "frame_${frame_count}_${saved_count}.jpg"
        opencv::imWrite $filename $frame
        puts "Saved frame to: $filename"
    }
}

;# Clean up
puts "Total frames processed: $frame_count"
puts "Frames saved: $saved_count"

opencv::videoCaptureRelease $cap
opencv::destroyAllWindows 
