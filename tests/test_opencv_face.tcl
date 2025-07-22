#!/usr/bin/env tclsh

;# Test script for TCL OpenCV face module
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

puts "Starting TCL OpenCV face module tests..."
puts "========================================="

;# Test: createLBPHFaceRecognizer
run_test "createLBPHFaceRecognizer" {
    set handle [::opencv::face::createLBPHFaceRecognizer]
    if {![string match "lbph_*" $handle]} {error "Invalid LBPH handle format"}
}

;# Test: createEigenFaceRecognizer
run_test "createEigenFaceRecognizer" {
    set handle [::opencv::face::createEigenFaceRecognizer]
    if {![string match "eigen_*" $handle]} {error "Invalid Eigen handle format"}
}

;# Test: createFisherFaceRecognizer
run_test "createFisherFaceRecognizer" {
    set handle [::opencv::face::createFisherFaceRecognizer]
    if {![string match "fisher_*" $handle]} {error "Invalid Fisher handle format"}
}

;# Test: createFacemarkLBF
run_test "createFacemarkLBF" {
    set handle [::opencv::face::createFacemarkLBF]
    if {![string match "facemarklbf_*" $handle]} {error "Invalid FacemarkLBF handle format"}
}

;# Test: createFacemarkAAM
run_test "createFacemarkAAM" {
    set handle [::opencv::face::createFacemarkAAM]
    if {![string match "facemarkaam_*" $handle]} {error "Invalid FacemarkAAM handle format"}
}

;# Test: createFacemarkKazemi
run_test "createFacemarkKazemi" {
    set handle [::opencv::face::createFacemarkKazemi]
    if {![string match "facemarkkazemi_*" $handle]} {error "Invalid FacemarkKazemi handle format"}
}

;# Test: createMACE
run_test "createMACE" {
    set handle [::opencv::face::createMACE]
    if {![string match "mace_*" $handle]} {error "Invalid MACE handle format"}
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