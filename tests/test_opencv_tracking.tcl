#!/usr/bin/env tclsh

;# Test script for TCL OpenCV tracking module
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

puts "Starting TCL OpenCV tracking module tests..."
puts "============================================"

;# Test: createKCF
run_test "createKCF" {
    set handle [::opencv::tracking::createKCF]
    if {![string match "tracker_kcf_*" $handle]} {error "Invalid KCF tracker handle format"}
}

;# Test: createMIL
run_test "createMIL" {
    set handle [::opencv::tracking::createMIL]
    if {![string match "tracker_mil_*" $handle]} {error "Invalid MIL tracker handle format"}
}

;# Test: createCSRT
run_test "createCSRT" {
    set handle [::opencv::tracking::createCSRT]
    if {![string match "tracker_csrt_*" $handle]} {error "Invalid CSRT tracker handle format"}
}

;# Test: createKalman
run_test "createKalman" {
    set handle [::opencv::tracking::createKalman]
    if {![string match "kalman_*" $handle]} {error "Invalid Kalman handle format"}
}

;# Test: createMOG2
run_test "createMOG2" {
    set handle [::opencv::tracking::bgsubCreateMOG2]
    if {![string match "bgsub_*" $handle]} {error "Invalid BGSub handle format"}
}

puts "============================================"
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