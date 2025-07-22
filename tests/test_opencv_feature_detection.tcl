#!/usr/bin/env tclsh
;# Test script for TCL OpenCV features2d (feature_detection) module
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
puts "Starting TCL OpenCV features2d module tests..."

;# Test: siftCreate
run_test "siftCreate handle" {
    set handle [::opencv::features2d::siftCreate]
    if {![string match "sift_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: orbCreate
run_test "orbCreate handle" {
    set handle [::opencv::features2d::orbCreate]
    if {![string match "orb_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: briskCreate
run_test "briskCreate handle" {
    set handle [::opencv::features2d::briskCreate]
    if {![string match "brisk_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: akazeCreate
run_test "akazeCreate handle" {
    set handle [::opencv::features2d::akazeCreate]
    if {![string match "akaze_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: fastCreate
run_test "fastCreate handle" {
    set handle [::opencv::features2d::fastCreate]
    if {![string match "fast_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: bfMatcherCreate
run_test "bfMatcherCreate handle" {
    set handle [::opencv::features2d::bfMatcherCreate]
    if {![string match "bfmatcher_*" $handle]} {error "Invalid handle format: $handle"}
}

;# Test: detectKeypoints missing args
run_test "detectKeypoints missing args" {
    set handle [::opencv::features2d::siftCreate]
    if {![catch {::opencv::features2d::detectKeypoints -detector_handle $handle} result]} {
        error "Should fail with missing -img argument"
    }
}
;# Test: computeDescriptors missing args
run_test "computeDescriptors missing args" {
    set handle [::opencv::features2d::siftCreate]
    if {![catch {::opencv::features2d::computeDescriptors -detector_handle $handle -img dummy} result]} {
        error "Should fail with missing -keypoints argument"
    }
}
;# Test: detectAndCompute missing args
run_test "detectAndCompute missing args" {
    set handle [::opencv::features2d::siftCreate]
    if {![catch {::opencv::features2d::detectAndCompute -detector_handle $handle} result]} {
        error "Should fail with missing -img argument"
    }
}
;# Test: bfMatcherMatch missing args
run_test "bfMatcherMatch missing args" {
    set handle [::opencv::features2d::bfMatcherCreate]
    if {![catch {::opencv::features2d::bfMatcherMatch -matcher_handle $handle -desc1 dummy} result]} {
        error "Should fail with missing -desc2 argument"
    }
}
;# Test: bfMatcherKnnMatch missing args
run_test "bfMatcherKnnMatch missing args" {
    set handle [::opencv::features2d::bfMatcherCreate]
    if {![catch {::opencv::features2d::bfMatcherKnnMatch -matcher_handle $handle -desc1 dummy -desc2 dummy} result]} {
        error "Should fail with missing -k argument"
    }
}

puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 