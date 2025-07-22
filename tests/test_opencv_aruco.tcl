#!/usr/bin/env tclsh

;# Test script for TCL OpenCV aruco module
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

puts "Starting TCL OpenCV aruco module tests..."
puts "========================================="

;# Test: getPredefinedDictionary argument validation
run_test "getPredefinedDictionary missing args" {
    if {![catch {::opencv::aruco::getPredefinedDictionary} result]} {
        error "Should fail with missing -dictId argument"
    }
}

;# Test: drawMarker argument validation
run_test "drawMarker missing args" {
    if {![catch {::opencv::aruco::drawMarker} result]} {
        error "Should fail with missing -dictHandle, -id, and -sidePixels arguments"
    }
}

;# Test: detectMarkers argument validation
run_test "detectMarkers missing args" {
    if {![catch {::opencv::aruco::detectMarkers} result]} {
        error "Should fail with missing -image and -dictHandle arguments"
    }
}

;# Test: drawDetectedMarkers argument validation
run_test "drawDetectedMarkers missing args" {
    if {![catch {::opencv::aruco::drawDetectedMarkers} result]} {
        error "Should fail with missing -image, -corners, and -ids arguments"
    }
}

;# Test: estimatePoseSingleMarkers argument validation
run_test "estimatePoseSingleMarkers missing args" {
    if {![catch {::opencv::aruco::estimatePoseSingleMarkers} result]} {
        error "Should fail with missing -corners, -markerLength, and -cameraMatrix arguments"
    }
}

;# Test: estimatePoseBoard argument validation
run_test "estimatePoseBoard missing args" {
    if {![catch {::opencv::aruco::estimatePoseBoard} result]} {
        error "Should fail with missing -corners, -ids, -boardHandle, -cameraMatrix, and -distCoeffs arguments"
    }
}

;# Test: refineDetectedMarkers argument validation
run_test "refineDetectedMarkers missing args" {
    if {![catch {::opencv::aruco::refineDetectedMarkers} result]} {
        error "Should fail with missing -image, -boardHandle, -detectedCorners, -detectedIds, -rejectedCorners, -cameraMatrix, and -distCoeffs arguments"
    }
}

;# Test: createGridBoard argument validation
run_test "createGridBoard missing args" {
    if {![catch {::opencv::aruco::createGridBoard} result]} {
        error "Should fail with missing -markersX, -markersY, -markerLength, -markerSeparation, and -dictHandle arguments"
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