#!/usr/bin/env tclsh
;# Test script for TCL OpenCV stereo module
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
puts "Starting TCL OpenCV stereo module tests..."

;# Test: createStereoBM handle
run_test "createStereoBM handle" {
    set handle [::opencv::stereo::createStereoBM]
    if {![string match "stereobm_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createStereoSGBM handle
run_test "createStereoSGBM handle" {
    set handle [::opencv::stereo::createStereoSGBM]
    if {![string match "stereosgbm_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: stereoBMCompute missing args
run_test "stereoBMCompute missing args" {
    if {![catch {::opencv::stereo::stereoBMCompute} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: stereoSGBMCompute missing args
run_test "stereoSGBMCompute missing args" {
    if {![catch {::opencv::stereo::stereoSGBMCompute} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: stereoBMGetBlockSize missing args
run_test "stereoBMGetBlockSize missing args" {
    if {![catch {::opencv::stereo::stereoBMGetBlockSize} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: stereoBMSetBlockSize missing args
run_test "stereoBMSetBlockSize missing args" {
    if {![catch {::opencv::stereo::stereoBMSetBlockSize} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: stereoSGBMGetBlockSize missing args
run_test "stereoSGBMGetBlockSize missing args" {
    if {![catch {::opencv::stereo::stereoSGBMGetBlockSize} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: stereoSGBMSetBlockSize missing args
run_test "stereoSGBMSetBlockSize missing args" {
    if {![catch {::opencv::stereo::stereoSGBMSetBlockSize} result]} {
        error "Should fail with missing -handle argument"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 