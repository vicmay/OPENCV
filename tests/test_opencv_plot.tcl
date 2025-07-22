#!/usr/bin/env tclsh

;# Test script for TCL OpenCV plot module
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

puts "Starting TCL OpenCV plot module tests..."
puts "========================================="

;# Test: createPlot2d argument validation
run_test "createPlot2d missing args" {
    if {![catch {::opencv::plot::createPlot2d} result]} {
        error "Should fail with missing -y argument"
    }
}

;# Test: plot2dSet argument validation
run_test "plot2dSet missing args" {
    if {![catch {::opencv::plot::plot2dSet} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: plot2dRender argument validation
run_test "plot2dRender missing args" {
    if {![catch {::opencv::plot::plot2dRender} result]} {
        error "Should fail with missing -handle argument"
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