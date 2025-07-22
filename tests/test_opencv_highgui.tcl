#!/usr/bin/env tclsh

;# Test script for TCL OpenCV highgui module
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

puts "Starting TCL OpenCV highgui module tests..."
puts "============================================"

;# Test: imshow argument validation
run_test "imshow missing args" {
    if {![catch {::opencv::highgui::imshow} result]} {
        error "Should fail with missing -windowName and -mat arguments"
    }
}

;# Test: waitKey argument validation
run_test "waitKey missing args" {
    if {![catch {::opencv::highgui::waitKey} result]} {
        error "Should fail with missing -delay argument"
    }
}

;# Test: destroyAllWindows
run_test "destroyAllWindows" {
    if {[catch {::opencv::highgui::destroyAllWindows} result]} {
        error "destroyAllWindows should not fail"
    }
}

;# Test: destroyWindow argument validation
run_test "destroyWindow missing args" {
    if {![catch {::opencv::highgui::destroyWindow} result]} {
        error "Should fail with missing windowName argument"
    }
}

;# Test: moveWindow argument validation
run_test "moveWindow missing args" {
    if {![catch {::opencv::highgui::moveWindow} result]} {
        error "Should fail with missing -windowName, -x, and -y arguments"
    }
}

;# Test: resizeWindow argument validation
run_test "resizeWindow missing args" {
    if {![catch {::opencv::highgui::resizeWindow} result]} {
        error "Should fail with missing -windowName, -width, and -height arguments"
    }
}

;# Test: setWindowTitle argument validation
run_test "setWindowTitle missing args" {
    if {![catch {::opencv::highgui::setWindowTitle} result]} {
        error "Should fail with missing -windowName and -title arguments"
    }
}

;# Test: namedWindow argument validation
run_test "namedWindow missing args" {
    if {![catch {::opencv::highgui::namedWindow} result]} {
        error "Should fail with missing -windowName argument"
    }
}

;# Test: setWindowProperty argument validation
run_test "setWindowProperty missing args" {
    if {![catch {::opencv::highgui::setWindowProperty} result]} {
        error "Should fail with missing -windowName, -propId, and -propValue arguments"
    }
}

;# Test: getWindowProperty argument validation
run_test "getWindowProperty missing args" {
    if {![catch {::opencv::highgui::getWindowProperty} result]} {
        error "Should fail with missing -windowName and -propId arguments"
    }
}

;# Test: createTrackbar argument validation
run_test "createTrackbar missing args" {
    if {![catch {::opencv::highgui::createTrackbar} result]} {
        error "Should fail with missing -trackbarName, -windowName, and -maxValue arguments"
    }
}

;# Test: setTrackbarPos argument validation
run_test "setTrackbarPos missing args" {
    if {![catch {::opencv::highgui::setTrackbarPos} result]} {
        error "Should fail with missing -trackbarName, -windowName, and -pos arguments"
    }
}

;# Test: getTrackbarPos argument validation
run_test "getTrackbarPos missing args" {
    if {![catch {::opencv::highgui::getTrackbarPos} result]} {
        error "Should fail with missing -trackbarName and -windowName arguments"
    }
}

;# Test: setMouseCallback argument validation
run_test "setMouseCallback missing args" {
    if {![catch {::opencv::highgui::setMouseCallback} result]} {
        error "Should fail with missing -windowName argument"
    }
}

;# Test: selectROI argument validation
run_test "selectROI missing args" {
    if {![catch {::opencv::highgui::selectROI} result]} {
        error "Should fail with missing -windowName and -img arguments"
    }
}

;# Test: selectROIs argument validation
run_test "selectROIs missing args" {
    if {![catch {::opencv::highgui::selectROIs} result]} {
        error "Should fail with missing -windowName and -img arguments"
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