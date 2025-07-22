#!/usr/bin/env tclsh

;# Test script for TCL OpenCV optflow module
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

puts "Starting TCL OpenCV optflow module tests..."
puts "============================================"

;# Test: createDualTVL1
run_test "createDualTVL1" {
    set handle [::opencv::optflow::createDualTVL1]
    if {![string match "dualtvl1_*" $handle]} {error "Invalid DualTVL1 handle format"}
}

;# Test: createDeepFlow
run_test "createDeepFlow" {
    set handle [::opencv::optflow::createDeepFlow]
    if {![string match "deepflow_*" $handle]} {error "Invalid DeepFlow handle format"}
}

;# Test: createPCAFlow
run_test "createPCAFlow" {
    set handle [::opencv::optflow::createPCAFlow]
    if {![string match "pcaflow_*" $handle]} {error "Invalid PCAFlow handle format"}
}

;# Test: createDenseRLOF
run_test "createDenseRLOF" {
    set handle [::opencv::optflow::createDenseRLOF]
    if {![string match "denserlof_*" $handle]} {error "Invalid DenseRLOF handle format"}
}

;# Test: createSimpleFlow
run_test "createSimpleFlow" {
    set handle [::opencv::optflow::createSimpleFlow]
    if {![string match "simpleflow_*" $handle]} {error "Invalid SimpleFlow handle format"}
}

;# Test: createSparseRLOF
run_test "createSparseRLOF" {
    set handle [::opencv::optflow::createSparseRLOF]
    if {![string match "sparserlof_*" $handle]} {error "Invalid SparseRLOF handle format"}
}

;# Test: createSparseToDense
run_test "createSparseToDense" {
    set handle [::opencv::optflow::createSparseToDense]
    if {![string match "sparsetodense_*" $handle]} {error "Invalid SparseToDense handle format"}
}

;# Test: info (should return error)
run_test "info skeleton" {
    if {[catch {::opencv::optflow::info} result]} {
        if {![string match *skeleton* $result]} {error "Unexpected error message: $result"}
    } else {
        error "info should fail with skeleton message"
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