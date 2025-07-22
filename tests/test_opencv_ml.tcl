#!/usr/bin/env tclsh

;# Test script for TCL OpenCV ml module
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

puts "Starting TCL OpenCV ml module tests..."
puts "======================================="

;# Test: SVM create
run_test "SVM create" {
    set handle [::opencv::ml::svmCreate]
    if {![string match "svm_*" $handle]} {error "Invalid SVM handle format"}
}

;# Test: SVM trainAuto argument validation
run_test "SVM trainAuto missing args" {
    set handle [::opencv::ml::svmCreate]
    if {![catch {::opencv::ml::svmTrainAuto $handle} result]} {
        error "Should fail with missing samples and responses arguments"
    }
}

;# Test: SVM predict argument validation
run_test "SVM predict missing args" {
    set handle [::opencv::ml::svmCreate]
    if {![catch {::opencv::ml::svmPredict $handle} result]} {
        error "Should fail with missing sample argument"
    }
}

;# Test: SVM setType argument validation
run_test "SVM setType missing args" {
    set handle [::opencv::ml::svmCreate]
    if {![catch {::opencv::ml::svmSetType $handle} result]} {
        error "Should fail with missing type argument"
    }
}

;# Test: SVM setKernel argument validation
run_test "SVM setKernel missing args" {
    set handle [::opencv::ml::svmCreate]
    if {![catch {::opencv::ml::svmSetKernel $handle} result]} {
        error "Should fail with missing kernelType argument"
    }
}

;# Test: SVM setC argument validation
run_test "SVM setC missing args" {
    set handle [::opencv::ml::svmCreate]
    if {![catch {::opencv::ml::svmSetC $handle} result]} {
        error "Should fail with missing C argument"
    }
}

;# Test: SVM setGamma argument validation
run_test "SVM setGamma missing args" {
    set handle [::opencv::ml::svmCreate]
    if {![catch {::opencv::ml::svmSetGamma $handle} result]} {
        error "Should fail with missing gamma argument"
    }
}

;# Test: SVM save argument validation
run_test "SVM save missing args" {
    set handle [::opencv::ml::svmCreate]
    if {![catch {::opencv::ml::svmSave $handle} result]} {
        error "Should fail with missing filename argument"
    }
}

;# Test: SVM load argument validation
run_test "SVM load missing args" {
    if {![catch {::opencv::ml::svmLoad} result]} {
        error "Should fail with missing filename argument"
    }
}

;# Test: KNearest create
run_test "KNearest create" {
    set handle [::opencv::ml::kNearestCreate]
    if {![string match "knn_*" $handle]} {error "Invalid KNearest handle format"}
}

;# Test: KNearest train argument validation
run_test "KNearest train missing args" {
    set handle [::opencv::ml::kNearestCreate]
    if {![catch {::opencv::ml::kNearestTrain $handle} result]} {
        error "Should fail with missing samples and responses arguments"
    }
}

;# Test: KNearest predict argument validation
run_test "KNearest predict missing args" {
    set handle [::opencv::ml::kNearestCreate]
    if {![catch {::opencv::ml::kNearestPredict $handle} result]} {
        error "Should fail with missing sample argument"
    }
}

;# Test: RTrees create
run_test "RTrees create" {
    set handle [::opencv::ml::rTreesCreate]
    if {![string match "rtrees_*" $handle]} {error "Invalid RTrees handle format"}
}

;# Test: RTrees train argument validation
run_test "RTrees train missing args" {
    set handle [::opencv::ml::rTreesCreate]
    if {![catch {::opencv::ml::rTreesTrain $handle} result]} {
        error "Should fail with missing samples and responses arguments"
    }
}

;# Test: RTrees predict argument validation
run_test "RTrees predict missing args" {
    set handle [::opencv::ml::rTreesCreate]
    if {![catch {::opencv::ml::rTreesPredict $handle} result]} {
        error "Should fail with missing sample argument"
    }
}

;# Test: ANNMLP create
run_test "ANNMLP create" {
    set handle [::opencv::ml::annMLPCreate]
    if {![string match "annmlp_*" $handle]} {error "Invalid ANNMLP handle format"}
}

;# Test: ANNMLP train argument validation
run_test "ANNMLP train missing args" {
    set handle [::opencv::ml::annMLPCreate]
    if {![catch {::opencv::ml::annMLPTrain $handle} result]} {
        error "Should fail with missing samples and responses arguments"
    }
}

;# Test: ANNMLP predict argument validation
run_test "ANNMLP predict missing args" {
    set handle [::opencv::ml::annMLPCreate]
    if {![catch {::opencv::ml::annMLPPredict $handle} result]} {
        error "Should fail with missing sample argument"
    }
}

puts "======================================="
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