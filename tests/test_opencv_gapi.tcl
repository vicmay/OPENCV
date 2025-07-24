#!/usr/bin/env tclsh

;# Test script for TCL OpenCV G-API module
load ./opencv.so
source ../tcl/opencv.tcl

set test_count 0
set passed_count 0
set failed_count 0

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

puts "Starting TCL OpenCV G-API module tests..."
puts "========================================="

set imgfile "../examples/drawing_demo.tcl"
if {![file exists "lena.jpg"]} {
    puts "Test image 'lena.jpg' not found, skipping image-based tests."
    exit 0
}

;# Test: createGraph
run_test "createGraph" {
    set graph [::opencv::gapi::createGraph]
    if {$graph eq ""} { error "No graph handle returned" }
}

;# Test: addBlur
run_test "addBlur" {
    set graph [::opencv::gapi::createGraph]
    set rc [::opencv::gapi::addBlur -graph $graph -ksize 5]
    if {$rc ne "OK"} { error "addBlur did not return OK" }
}

;# Test: run (blur image)
run_test "run (blur image)" {
    set img [::opencv::imgcodecs::imread "lena.jpg"]
    set graph [::opencv::gapi::createGraph]
    set rc [::opencv::gapi::addBlur -graph $graph -ksize 5]
    set out [::opencv::gapi::run -graph $graph -input $img]
    if {$out eq ""} { error "No output image returned" }
    ::opencv::imgcodecs::imwrite "gapi_blur_result.jpg" $out
    if {![file exists "gapi_blur_result.jpg"]} { error "Output file not created" }
}

puts "========================================="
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