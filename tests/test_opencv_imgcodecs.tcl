#!/usr/bin/env tclsh

;# Test script for TCL OpenCV imgcodecs module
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

puts "Starting TCL OpenCV imgcodecs module tests..."
puts "============================================="

;# Test: imread argument validation
run_test "imread missing args" {
    if {![catch {::opencv::imgcodecs::imread} result]} {
        error "Should fail with missing -filename argument"
    }
}

;# Test: imwrite argument validation
run_test "imwrite missing args" {
    if {![catch {::opencv::imgcodecs::imwrite} result]} {
        error "Should fail with missing -filename and -mat arguments"
    }
}

;# Test: imdecode argument validation
run_test "imdecode missing args" {
    if {![catch {::opencv::imgcodecs::imdecode} result]} {
        error "Should fail with missing -byte_array and -flags arguments"
    }
}

;# Test: imencode argument validation
run_test "imencode missing args" {
    if {![catch {::opencv::imgcodecs::imencode} result]} {
        error "Should fail with missing -ext and -mat arguments"
    }
}

puts "============================================="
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