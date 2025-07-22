#!/usr/bin/env tclsh
;# Test script for TCL OpenCV tracking module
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
puts "Starting TCL OpenCV tracking module tests..."

;# Test: createKCF handle
run_test "createKCF handle" {
    set handle [::opencv::tracking::createKCF]
    if {![string match "tracker_kcf_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createMIL handle
run_test "createMIL handle" {
    set handle [::opencv::tracking::createMIL]
    if {![string match "tracker_mil_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createCSRT handle
run_test "createCSRT handle" {
    set handle [::opencv::tracking::createCSRT]
    if {![string match "tracker_csrt_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createKalman handle
run_test "createKalman handle" {
    set handle [::opencv::tracking::createKalman]
    if {![string match "kalman_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: bgsubCreateMOG2 handle
run_test "bgsubCreateMOG2 handle" {
    set handle [::opencv::tracking::bgsubCreateMOG2]
    if {![string match "bgsub_mog2_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: kalmanInit missing args
run_test "kalmanInit missing args" {
    if {![catch {::opencv::tracking::kalmanInit} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: kalmanPredict missing args
run_test "kalmanPredict missing args" {
    if {![catch {::opencv::tracking::kalmanPredict} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: kalmanCorrect missing args
run_test "kalmanCorrect missing args" {
    if {![catch {::opencv::tracking::kalmanCorrect} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: bgsubApply missing args
run_test "bgsubApply missing args" {
    if {![catch {::opencv::tracking::bgsubApply} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: bgsubGetBackgroundImage missing args
run_test "bgsubGetBackgroundImage missing args" {
    if {![catch {::opencv::tracking::bgsubGetBackgroundImage} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: trackerInit missing args
run_test "trackerInit missing args" {
    if {![catch {::opencv::tracking::trackerInit} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: trackerUpdate missing args
run_test "trackerUpdate missing args" {
    if {![catch {::opencv::tracking::trackerUpdate} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: calcOpticalFlowPyrLK missing args
run_test "calcOpticalFlowPyrLK missing args" {
    if {![catch {::opencv::tracking::calcOpticalFlowPyrLK} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: calcOpticalFlowFarneback missing args
run_test "calcOpticalFlowFarneback missing args" {
    if {![catch {::opencv::tracking::calcOpticalFlowFarneback} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: buildOpticalFlowPyramid missing args
run_test "buildOpticalFlowPyramid missing args" {
    if {![catch {::opencv::tracking::buildOpticalFlowPyramid} result]} {
        error "Should fail with missing -img argument"
    }
}
;# Test: estimateRigidTransform missing args
run_test "estimateRigidTransform missing args" {
    if {![catch {::opencv::tracking::estimateRigidTransform} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: findTransformECC missing args
run_test "findTransformECC missing args" {
    if {![catch {::opencv::tracking::findTransformECC} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: CamShift missing args
run_test "CamShift missing args" {
    if {![catch {::opencv::tracking::CamShift} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: meanShift missing args
run_test "meanShift missing args" {
    if {![catch {::opencv::tracking::meanShift} result]} {
        error "Should fail with missing required arguments"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 