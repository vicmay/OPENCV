#!/usr/bin/env tclsh
;# Test script for TCL OpenCV surfaceMatching module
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
puts "Starting TCL OpenCV surfaceMatching module tests..."

;# Test: createPPF3DDetector handle
run_test "createPPF3DDetector handle" {
    set handle [::opencv::surfaceMatching::createPPF3DDetector]
    if {![string match "ppf3d_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createICP handle
run_test "createICP handle" {
    set handle [::opencv::surfaceMatching::createICP]
    if {![string match "icp_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: ppf3dTrainModel missing args
run_test "ppf3dTrainModel missing args" {
    if {![catch {::opencv::surfaceMatching::ppf3dTrainModel} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: ppf3dMatch missing args
run_test "ppf3dMatch missing args" {
    if {![catch {::opencv::surfaceMatching::ppf3dMatch} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: ppf3dSetSearchParams missing args
run_test "ppf3dSetSearchParams missing args" {
    if {![catch {::opencv::surfaceMatching::ppf3dSetSearchParams} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: icpRegisterModelToScene missing args
run_test "icpRegisterModelToScene missing args" {
    if {![catch {::opencv::surfaceMatching::icpRegisterModelToScene} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: icpRegisterModelToScenePoses missing args
run_test "icpRegisterModelToScenePoses missing args" {
    if {![catch {::opencv::surfaceMatching::icpRegisterModelToScenePoses} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: loadPLYSimple missing args
run_test "loadPLYSimple missing args" {
    if {![catch {::opencv::surfaceMatching::loadPLYSimple} result]} {
        error "Should fail with missing -filename argument"
    }
}
;# Test: writePLY missing args
run_test "writePLY missing args" {
    if {![catch {::opencv::surfaceMatching::writePLY} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: poseGetPoseMatrix missing args
run_test "poseGetPoseMatrix missing args" {
    if {![catch {::opencv::surfaceMatching::poseGetPoseMatrix} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: poseGetTranslation missing args
run_test "poseGetTranslation missing args" {
    if {![catch {::opencv::surfaceMatching::poseGetTranslation} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: poseGetQuaternion missing args
run_test "poseGetQuaternion missing args" {
    if {![catch {::opencv::surfaceMatching::poseGetQuaternion} result]} {
        error "Should fail with missing -handle argument"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 