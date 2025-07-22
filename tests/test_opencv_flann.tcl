#!/usr/bin/env tclsh
;# Test script for TCL OpenCV flann module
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
puts "Starting TCL OpenCV flann module tests..."

;# Test: createIndex missing args
run_test "createIndex missing args" {
    if {![catch {::opencv::flann::createIndex} result]} {
        error "Should fail with missing -dataset argument"
    }
}
;# Test: knnSearch missing args
run_test "knnSearch missing args" {
    if {![catch {::opencv::flann::knnSearch} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: radiusSearch missing args
run_test "radiusSearch missing args" {
    if {![catch {::opencv::flann::radiusSearch} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: saveIndex missing args
run_test "saveIndex missing args" {
    if {![catch {::opencv::flann::saveIndex} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: loadIndex missing args
run_test "loadIndex missing args" {
    if {![catch {::opencv::flann::loadIndex} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: releaseIndex missing args
run_test "releaseIndex missing args" {
    if {![catch {::opencv::flann::releaseIndex} result]} {
        error "Should fail with missing required argument"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 