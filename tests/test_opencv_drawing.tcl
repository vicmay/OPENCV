#!/usr/bin/env tclsh

;# Test script for TCL OpenCV drawing module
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

puts "Starting TCL OpenCV drawing module tests..."
puts "============================================"

;# Test: line argument validation
run_test "line missing args" {
    if {![catch {::opencv::drawing::line} result]} {
        error "Should fail with missing -mat, -pt1, -pt2, and -color arguments"
    }
}

;# Test: rectangle argument validation
run_test "rectangle missing args" {
    if {![catch {::opencv::drawing::rectangle} result]} {
        error "Should fail with missing -mat, -pt1, -pt2, and -color arguments"
    }
}

;# Test: circle argument validation
run_test "circle missing args" {
    if {![catch {::opencv::drawing::circle} result]} {
        error "Should fail with missing -mat, -center, -radius, and -color arguments"
    }
}

;# Test: ellipse argument validation
run_test "ellipse missing args" {
    if {![catch {::opencv::drawing::ellipse} result]} {
        error "Should fail with missing -mat, -center, -axes, -angle, -startAngle, -endAngle, and -color arguments"
    }
}

;# Test: putText argument validation
run_test "putText missing args" {
    if {![catch {::opencv::drawing::putText} result]} {
        error "Should fail with missing -mat, -text, -org, -font, -scale, and -color arguments"
    }
}

;# Test: polylines argument validation
run_test "polylines missing args" {
    if {![catch {::opencv::drawing::polylines} result]} {
        error "Should fail with missing -mat, -pts, and -color arguments"
    }
}

;# Test: fillPoly argument validation
run_test "fillPoly missing args" {
    if {![catch {::opencv::drawing::fillPoly} result]} {
        error "Should fail with missing -mat, -pts, and -color arguments"
    }
}

;# Test: drawMarker argument validation
run_test "drawMarker missing args" {
    if {![catch {::opencv::drawing::drawMarker} result]} {
        error "Should fail with missing -mat, -position, and -color arguments"
    }
}

;# Test: arrowedLine argument validation
run_test "arrowedLine missing args" {
    if {![catch {::opencv::drawing::arrowedLine} result]} {
        error "Should fail with missing -mat, -pt1, -pt2, and -color arguments"
    }
}

;# Test: fillConvexPoly argument validation
run_test "fillConvexPoly missing args" {
    if {![catch {::opencv::drawing::fillConvexPoly} result]} {
        error "Should fail with missing -mat, -pts, and -color arguments"
    }
}

;# Test: drawContours argument validation
run_test "drawContours missing args" {
    if {![catch {::opencv::drawing::drawContours} result]} {
        error "Should fail with missing -mat, -contours, and -color arguments"
    }
}

;# Test: drawChessboardCorners argument validation
run_test "drawChessboardCorners missing args" {
    if {![catch {::opencv::drawing::drawChessboardCorners} result]} {
        error "Should fail with missing -mat, -patternSize, and -corners arguments"
    }
}

;# Test: drawKeypoints argument validation
run_test "drawKeypoints missing args" {
    if {![catch {::opencv::drawing::drawKeypoints} result]} {
        error "Should fail with missing -mat, -keypoints, and -color arguments"
    }
}

;# Test: drawMatches argument validation
run_test "drawMatches missing args" {
    if {![catch {::opencv::drawing::drawMatches} result]} {
        error "Should fail with missing -img1, -keypoints1, -img2, -keypoints2, -matches1to2, and -outImg arguments"
    }
}

puts "============================================"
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