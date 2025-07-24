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

if {![file exists "lena.jpg"]} {
    puts "Test image 'lena.jpg' not found, skipping image-based tests."
    exit 0
}

;# Test: createGraph (single input/output)
run_test "createGraph (single input/output)" {
    set graph [::opencv::gapi::createGraph]
    if {$graph eq ""} { error "No graph handle returned" }
    ::opencv::gapi::destroyGraph -graph $graph
}

;# Test: createGraph (multi input/output)
run_test "createGraph (multi input/output)" {
    set graph [::opencv::gapi::createGraph -inputs {in1 in2} -outputs {out1 out2}]
    if {$graph eq ""} { error "No graph handle returned" }
    ::opencv::gapi::destroyGraph -graph $graph
}

;# Test: addBlur, addCvtColor, run (single input/output)
run_test "addBlur, addCvtColor, run (single input/output)" {
    set graph [::opencv::gapi::createGraph]
    ::opencv::gapi::addBlur -graph $graph -ksize 5
    ::opencv::gapi::addCvtColor -graph $graph -code 6
    set img [::opencv::imgcodecs::imread "lena.jpg"]
    set outs [::opencv::gapi::run -graph $graph -inputs [list $img]]
    if {[llength $outs] != 1} { error "Expected 1 output, got [llength $outs]" }
    ::opencv::imgcodecs::imwrite "gapi_blur_gray.jpg" [lindex $outs 0]
    ::opencv::gapi::destroyGraph -graph $graph
}

;# Test: multi-input, multi-output graph
run_test "multi-input, multi-output graph" {
    set graph [::opencv::gapi::createGraph -inputs {in1 in2} -outputs {out1 out2}]
    ::opencv::gapi::addBlur -graph $graph -ksize 5 -inputIndex 0
    ::opencv::gapi::addCvtColor -graph $graph -code 6 -inputIndex 1
    set img1 [::opencv::imgcodecs::imread "lena.jpg"]
    set img2 [::opencv::imgcodecs::imread "lena.jpg"]
    set outs [::opencv::gapi::run -graph $graph -inputs [list $img1 $img2]]
    if {[llength $outs] != 2} { error "Expected 2 outputs, got [llength $outs]" }
    ::opencv::imgcodecs::imwrite "gapi_blur_multi.jpg" [lindex $outs 0]
    ::opencv::imgcodecs::imwrite "gapi_gray_multi.jpg" [lindex $outs 1]
    ::opencv::gapi::destroyGraph -graph $graph
}

;# Test: advanced graph topology (branching)
run_test "advanced graph topology (branching)" {
    set graph [::opencv::gapi::createGraph -inputs {in1} -outputs {out1 out2}]
    ::opencv::gapi::addBlur -graph $graph -ksize 5 -inputIndex 0
    ::opencv::gapi::addCvtColor -graph $graph -code 6 -inputIndex 1
    set img [::opencv::imgcodecs::imread "lena.jpg"]
    set outs [::opencv::gapi::run -graph $graph -inputs [list $img]]
    if {[llength $outs] != 2} { error "Expected 2 outputs, got [llength $outs]" }
    ::opencv::imgcodecs::imwrite "gapi_blur_branch.jpg" [lindex $outs 0]
    ::opencv::imgcodecs::imwrite "gapi_gray_branch.jpg" [lindex $outs 1]
    ::opencv::gapi::destroyGraph -graph $graph
}

;# Test: backend selection
run_test "backend selection (ocl)" {
    set graph [::opencv::gapi::createGraph]
    ::opencv::gapi::addBlur -graph $graph -ksize 5
    ::opencv::gapi::setBackend -graph $graph -backend ocl
    set img [::opencv::imgcodecs::imread "lena.jpg"]
    set outs [::opencv::gapi::run -graph $graph -inputs [list $img]]
    if {[llength $outs] != 1} { error "Expected 1 output, got [llength $outs]" }
    ::opencv::imgcodecs::imwrite "gapi_blur_ocl.jpg" [lindex $outs 0]
    ::opencv::gapi::destroyGraph -graph $graph
}

;# Test: error handling (invalid handle)
run_test "error handling (invalid handle)" {
    if {![catch {::opencv::gapi::destroyGraph -graph bogus_handle}]} {
        error "Expected error for invalid handle"
    }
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