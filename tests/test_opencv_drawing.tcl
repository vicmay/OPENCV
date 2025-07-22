#!/usr/bin/env tclsh
;# Test script for TCL OpenCV drawing module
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
puts "Starting TCL OpenCV drawing module tests..."

;# Test: line missing args
run_test "line missing args" {
    if {![catch {::opencv::drawing::line} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: rectangle missing args
run_test "rectangle missing args" {
    if {![catch {::opencv::drawing::rectangle} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: circle missing args
run_test "circle missing args" {
    if {![catch {::opencv::drawing::circle} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: ellipse missing args
run_test "ellipse missing args" {
    if {![catch {::opencv::drawing::ellipse} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: putText missing args
run_test "putText missing args" {
    if {![catch {::opencv::drawing::putText} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: polylines missing args
run_test "polylines missing args" {
    if {![catch {::opencv::drawing::polylines} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: fillPoly missing args
run_test "fillPoly missing args" {
    if {![catch {::opencv::drawing::fillPoly} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: drawMarker missing args
run_test "drawMarker missing args" {
    if {![catch {::opencv::drawing::drawMarker} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: arrowedLine missing args
run_test "arrowedLine missing args" {
    if {![catch {::opencv::drawing::arrowedLine} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: fillConvexPoly missing args
run_test "fillConvexPoly missing args" {
    if {![catch {::opencv::drawing::fillConvexPoly} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: drawContours missing args
run_test "drawContours missing args" {
    if {![catch {::opencv::drawing::drawContours} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: drawChessboardCorners missing args
run_test "drawChessboardCorners missing args" {
    if {![catch {::opencv::drawing::drawChessboardCorners} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: drawKeypoints missing args
run_test "drawKeypoints missing args" {
    if {![catch {::opencv::drawing::drawKeypoints} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: drawMatches missing args
run_test "drawMatches missing args" {
    if {![catch {::opencv::drawing::drawMatches} result]} {
        error "Should fail with missing arguments"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 