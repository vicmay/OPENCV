#!/usr/bin/env tclsh
;# Test script for TCL OpenCV calib3d module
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
puts "Starting TCL OpenCV calib3d module tests..."

;# Test: calibrateCamera missing args
run_test "calibrateCamera missing args" {
    if {![catch {::opencv::calib3d::calibrateCamera} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: solvePnP missing args
run_test "solvePnP missing args" {
    if {![catch {::opencv::calib3d::solvePnP} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: findFundamentalMat missing args
run_test "findFundamentalMat missing args" {
    if {![catch {::opencv::calib3d::findFundamentalMat} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: findHomography missing args
run_test "findHomography missing args" {
    if {![catch {::opencv::calib3d::findHomography} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: projectPoints missing args
run_test "projectPoints missing args" {
    if {![catch {::opencv::calib3d::projectPoints} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: triangulatePoints missing args
run_test "triangulatePoints missing args" {
    if {![catch {::opencv::calib3d::triangulatePoints} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: stereoCalibrate missing args
run_test "stereoCalibrate missing args" {
    if {![catch {::opencv::calib3d::stereoCalibrate} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: stereoRectify missing args
run_test "stereoRectify missing args" {
    if {![catch {::opencv::calib3d::stereoRectify} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: undistortPoints missing args
run_test "undistortPoints missing args" {
    if {![catch {::opencv::calib3d::undistortPoints} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: initUndistortRectifyMap missing args
run_test "initUndistortRectifyMap missing args" {
    if {![catch {::opencv::calib3d::initUndistortRectifyMap} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: reprojectImageTo3D missing args
run_test "reprojectImageTo3D missing args" {
    if {![catch {::opencv::calib3d::reprojectImageTo3D} result]} {
        error "Should fail with missing arguments"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 