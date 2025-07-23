#!/usr/bin/env tclsh

;# Test script for TCL OpenCV text module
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

puts "Starting TCL OpenCV text module tests..."
puts "========================================="

;# Test: createERFilterNM1 argument validation
run_test "createERFilterNM1 missing args" {
    if {![catch {::opencv::text::createERFilterNM1} result]} {
        error "Should fail with missing -filename argument"
    }
}

;# Test: createOCRTesseract
run_test "createOCRTesseract" {
    set handle [::opencv::text::createOCRTesseract]
    if {![string match "ocrtess_*" $handle]} {error "Invalid OCRTesseract handle format"}
}

;# Test: createOCRHMMDecoder argument validation
run_test "createOCRHMMDecoder missing args" {
    if {![catch {::opencv::text::createOCRHMMDecoder} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: createOCRBeamSearchDecoder argument validation
run_test "createOCRBeamSearchDecoder missing args" {
    if {![catch {::opencv::text::createOCRBeamSearchDecoder} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: createTextDetector (should return error)
run_test "createTextDetector not available" {
    if {[catch {::opencv::text::createTextDetector} result]} {
        if {![string match -nocase "*not available*" $result]} {error "Unexpected error message: $result"}
    } else {
        error "createTextDetector should fail with not available message"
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