#!/usr/bin/env tclsh
;# Test script for TCL OpenCV stitching module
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
puts "Starting TCL OpenCV stitching module tests..."

;# Test: stitcherCreate handle
run_test "stitcherCreate handle" {
    set handle [::opencv::stitching::stitcherCreate]
    if {![string match "stitcher_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: stitcherDestroy missing args
run_test "stitcherDestroy missing args" {
    if {![catch {::opencv::stitching::stitcherDestroy} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: stitcherSetMode missing args
run_test "stitcherSetMode missing args" {
    if {![catch {::opencv::stitching::stitcherSetMode} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: stitcherEstimateTransform missing args
run_test "stitcherEstimateTransform missing args" {
    if {![catch {::opencv::stitching::stitcherEstimateTransform} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: stitcherComposePanorama missing args
run_test "stitcherComposePanorama missing args" {
    if {![catch {::opencv::stitching::stitcherComposePanorama} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: stitcherStatus missing args
run_test "stitcherStatus missing args" {
    if {![catch {::opencv::stitching::stitcherStatus} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: stitchImages missing args
run_test "stitchImages missing args" {
    if {![catch {::opencv::stitching::stitchImages} result]} {
        error "Should fail with missing -images argument"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 