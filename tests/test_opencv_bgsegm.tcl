#!/usr/bin/env tclsh

;# Test script for TCL OpenCV bgsegm module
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

puts "Starting TCL OpenCV bgsegm module tests..."
puts "==========================================="

;# Test: createBackgroundSubtractorMOG
run_test "createBackgroundSubtractorMOG" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorMOG]
    if {![string match "bgsegm_mog_*" $handle]} {error "Invalid MOG handle format"}
}

;# Test: createBackgroundSubtractorGMG
run_test "createBackgroundSubtractorGMG" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorGMG]
    if {![string match "bgsegm_gmg_*" $handle]} {error "Invalid GMG handle format"}
}

;# Test: createBackgroundSubtractorCNT
run_test "createBackgroundSubtractorCNT" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorCNT]
    if {![string match "bgsegm_cnt_*" $handle]} {error "Invalid CNT handle format"}
}

;# Test: createBackgroundSubtractorGSOC
run_test "createBackgroundSubtractorGSOC" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorGSOC]
    if {![string match "bgsegm_gsoc_*" $handle]} {error "Invalid GSOC handle format"}
}

;# Test: createBackgroundSubtractorLSBP
run_test "createBackgroundSubtractorLSBP" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorLSBP]
    if {![string match "bgsegm_lsbp_*" $handle]} {error "Invalid LSBP handle format"}
}

;# Test: apply argument validation
run_test "apply missing args" {
    if {![catch {::opencv::bgsegm::apply} result]} {
        error "Should fail with missing -handle and -image arguments"
    }
}

;# Test: getBackgroundImage argument validation
run_test "getBackgroundImage missing args" {
    if {![catch {::opencv::bgsegm::getBackgroundImage} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: clear argument validation
run_test "clear missing args" {
    if {![catch {::opencv::bgsegm::clear} result]} {
        error "Should fail with missing -handle argument"
    }
}

puts "==========================================="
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