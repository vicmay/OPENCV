#!/usr/bin/env tclsh
;# Test script for TCL OpenCV bgsegm module
load ./opencv.so
source ../tcl/opencv.tcl
set test_count 0; set passed_count 0; set failed_count 0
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

;# Test: createBackgroundSubtractorMOG handle
run_test "createBackgroundSubtractorMOG handle" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorMOG]
    if {![string match "bgsegm_mog_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createBackgroundSubtractorGMG handle
run_test "createBackgroundSubtractorGMG handle" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorGMG]
    if {![string match "bgsegm_gmg_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createBackgroundSubtractorCNT handle
run_test "createBackgroundSubtractorCNT handle" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorCNT]
    if {![string match "bgsegm_cnt_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createBackgroundSubtractorGSOC handle
run_test "createBackgroundSubtractorGSOC handle" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorGSOC]
    if {![string match "bgsegm_gsoc_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createBackgroundSubtractorLSBP handle
run_test "createBackgroundSubtractorLSBP handle" {
    set handle [::opencv::bgsegm::createBackgroundSubtractorLSBP]
    if {![string match "bgsegm_lsbp_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: apply missing args
run_test "apply missing args" {
    if {![catch {::opencv::bgsegm::apply} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: getBackgroundImage missing args
run_test "getBackgroundImage missing args" {
    if {![catch {::opencv::bgsegm::getBackgroundImage} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: clear missing args
run_test "clear missing args" {
    if {![catch {::opencv::bgsegm::clear} result]} {
        error "Should fail with missing -handle argument"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 