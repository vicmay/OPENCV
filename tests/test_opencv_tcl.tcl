#!/usr/bin/env tclsh

;# Test script for TCL OpenCV bindings
;# Tests all major functionality

#package require opencv
load ./opencv.so
source ../tcl/opencv.tcl

;# Test counter
set test_count 0
set passed_count 0
set failed_count 0

;# Test procedure
proc run_test {test_name test_body} {
    global test_count passed_count failed_count
    
    incr test_count
    puts "Test $test_count: $test_name"
    
    if {[catch {eval $test_body} result]} {
        puts "  FAILED: $result"
        incr failed_count
        return 0
    } else {
        puts "  PASSED"
        incr passed_count
        return 1
    }
}

puts "Starting TCL OpenCV bindings tests..."
puts "======================================"

;# Test 1: Matrix creation
run_test "Matrix Creation" {
    set mat [opencv::create_mat 100 200 $opencv::CV_8UC3]
    if {$mat eq ""} {error "Failed to create matrix"}
    if {![string match "mat_*" $mat]} {error "Invalid matrix name format"}
}

;# Test 2: Matrix creation with name
run_test "Matrix Creation with Name" {
    set mat [opencv::create_mat 50 75 $opencv::CV_8UC1 "test_mat"]
    if {$mat ne "test_mat"} {error "Matrix name not set correctly"}
}

;# Test 3: Matrix destruction
run_test "Matrix Destruction" {
    set mat [opencv::create_mat 10 10 $opencv::CV_8UC1 "temp_mat"]
    opencv::mat_destroy $mat
    ;# Should not throw error
}

;# Test 4: Color constants
run_test "Color Constants" {
    if {$opencv::COLOR_BGR2GRAY != 6} {error "COLOR_BGR2GRAY constant incorrect"}
    if {$opencv::COLOR_RGB2GRAY != 7} {error "COLOR_RGB2GRAY constant incorrect"}
    if {$opencv::COLOR_BGR2HSV != 40} {error "COLOR_BGR2HSV constant incorrect"}
}

;# Test 5: Matrix types
run_test "Matrix Types" {
    if {$opencv::CV_8UC1 != 0} {error "CV_8UC1 constant incorrect"}
    if {$opencv::CV_8UC3 != 16} {error "CV_8UC3 constant incorrect"}
    if {$opencv::CV_32FC1 != 5} {error "CV_32FC1 constant incorrect"}
}

;# Test 6: Threshold types
run_test "Threshold Types" {
    if {$opencv::THRESH_BINARY != 0} {error "THRESH_BINARY constant incorrect"}
    if {$opencv::THRESH_BINARY_INV != 1} {error "THRESH_BINARY_INV constant incorrect"}
}

;# Test 7: Interpolation methods
run_test "Interpolation Methods" {
    if {$opencv::INTER_NEAREST != 0} {error "INTER_NEAREST constant incorrect"}
    if {$opencv::INTER_LINEAR != 1} {error "INTER_LINEAR constant incorrect"}
    if {$opencv::INTER_CUBIC != 2} {error "INTER_CUBIC constant incorrect"}
}

;# Test 8: Flip codes
run_test "Flip Codes" {
    if {$opencv::FLIP_HORIZONTAL != 1} {error "FLIP_HORIZONTAL constant incorrect"}
    if {$opencv::FLIP_VERTICAL != 0} {error "FLIP_VERTICAL constant incorrect"}
    if {$opencv::FLIP_BOTH != -1} {error "FLIP_BOTH constant incorrect"}
}

;# Test 9: Video codecs
run_test "Video Codecs" {
    if {$opencv::FOURCC_MJPG != 1196444237} {error "FOURCC_MJPG constant incorrect"}
    if {$opencv::FOURCC_XVID != 1145656920} {error "FOURCC_XVID constant incorrect"}
}

;# Test 10: Create a test image and save it
run_test "Image Creation and Saving" {
    set test_img [opencv::create_mat 100 100 $opencv::CV_8UC3 "test_image"]
    
    ;# Fill with a pattern (this would require pixel manipulation in a real implementation)
    ;# For now, just test that we can create and reference the image
    
    opencv::save_image "test_output.jpg" $test_img
    if {![file exists "test_output.jpg"]} {error "Failed to save test image"}
}

;# Test 11: Color conversion (create a test image first)
run_test "Color Conversion" {
    set test_img [opencv::create_mat 50 50 $opencv::CV_8UC3 "test_color"]
    set gray [opencv::convert_color $test_img $opencv::COLOR_BGR2GRAY]
    if {$gray eq ""} {error "Color conversion failed"}
}

;# Test 12: Gaussian blur
run_test "Gaussian Blur" {
    set test_img [opencv::create_mat 50 50 $opencv::CV_8UC3 "test_blur"]
    set blurred [opencv::blur_image $test_img 5 5 1.0]
    if {$blurred eq ""} {error "Gaussian blur failed"}
}

;# Test 13: Threshold
run_test "Threshold" {
    set test_img [opencv::create_mat 50 50 $opencv::CV_8UC1 "test_threshold"]
    set thresholded [opencv::apply_threshold $test_img 128.0 255.0]
    if {$thresholded eq ""} {error "Threshold failed"}
}

;# Test 14: Canny edge detection
run_test "Canny Edge Detection" {
    set test_img [opencv::create_mat 50 50 $opencv::CV_8UC1 "test_canny"]
    set edges [opencv::detect_edges $test_img 50.0 150.0]
    if {$edges eq ""} {error "Canny edge detection failed"}
}

;# Test 15: Image resize
run_test "Image Resize" {
    set test_img [opencv::create_mat 100 100 $opencv::CV_8UC3 "test_resize"]
    set resized [opencv::resize_image $test_img [list 50 50]]
    if {$resized eq ""} {error "Image resize failed"}
}

;# Test 16: Image flip
run_test "Image Flip" {
    set test_img [opencv::create_mat 50 50 $opencv::CV_8UC3 "test_flip"]
    set flipped [opencv::flip_image $test_img $opencv::FLIP_HORIZONTAL]
    if {$flipped eq ""} {error "Image flip failed"}
}

;# Test 17: Drawing functions
run_test "Drawing Functions" {
    set canvas [opencv::create_mat 200 200 $opencv::CV_8UC3 "test_canvas"]
    
    ;# Test line drawing
    set canvas [opencv::draw_line $canvas [list 10 10] [list 190 190] [list 255 0 0]]
    
    ;# Test rectangle drawing
    set canvas [opencv::draw_rectangle $canvas [list 20 20] [list 80 80] [list 0 255 0]]
    
    ;# Test circle drawing
    set canvas [opencv::draw_circle $canvas [list 100 100] 30 [list 0 0 255]]
    
    ;# Test text drawing
    set canvas [opencv::draw_text $canvas "Test" [list 50 150] [list 255 255 255]]
    
    if {$canvas eq ""} {error "Drawing functions failed"}
}

;# Test 18: Feature detection
run_test "Feature Detection" {
    set test_img [opencv::create_mat 100 100 $opencv::CV_8UC1 "test_features"]
    
    ;# Test corner detection
    set corners [opencv::find_corners $test_img 10 0.01]
    if {![llength $corners]} {error "Feature detection failed"}
    
    ;# Test Harris corners
    set harris [opencv::harris_corners $test_img 2 3]
    if {$harris eq ""} {error "Harris corner detection failed"}
}

;# Test 19: Command aliases (camelCase)
run_test "Command Aliases" {
    ;# Test that camelCase aliases work
    set mat1 [matCreate 10 10 $opencv::CV_8UC1]
    set mat2 [matCreate 10 10 $opencv::CV_8UC1]
    
    if {$mat1 eq "" || $mat2 eq ""} {error "CamelCase aliases failed"}
    
    ;# Test other aliases
    set gray [cvtColor $mat1 $opencv::COLOR_BGR2GRAY]
    if {$gray eq ""} {error "cvtColor alias failed"}
    
    set blurred [gaussianBlur $mat2 3 3]
    if {$blurred eq ""} {error "gaussianBlur alias failed"}
}

;# Test 20: Error handling
run_test "Error Handling" {
    ;# Test invalid matrix type
    if {![catch {opencv::create_mat 10 10 "INVALID_TYPE"} result]} {
        error "Should have failed with invalid matrix type"
    }
    
    ;# Test invalid dimensions
    if {![catch {opencv::create_mat -1 10 $opencv::CV_8UC1} result]} {
        error "Should have failed with negative dimensions"
    }
}

puts "======================================"
puts "Test Results:"
puts "  Total tests: $test_count"
puts "  Passed: $passed_count"
puts "  Failed: $failed_count"

if {$failed_count > 0} {
    puts "Some tests failed!"
    exit 1
} else {
    puts "All tests passed!"
    exit 0
} 
