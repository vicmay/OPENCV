#!/usr/bin/env tclsh

;# Test script for TCL OpenCV saliency module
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

puts "Starting TCL OpenCV saliency module tests..."
puts "============================================"

;# Test: createSpectralResidual
run_test "createSpectralResidual" {
    set handle [::opencv::saliency::createSpectralResidual]
    if {![string match "spectral_*" $handle]} {error "Invalid handle format"}
}

;# Test: createFineGrained
run_test "createFineGrained" {
    set handle [::opencv::saliency::createFineGrained]
    if {![string match "finegrained_*" $handle]} {error "Invalid handle format"}
}

;# Test: createMotionBinWangApr2014
run_test "createMotionBinWangApr2014" {
    set handle [::opencv::saliency::createMotionBinWangApr2014]
    if {![string match "motion_*" $handle]} {error "Invalid handle format"}
}

;# Test: createObjectnessBING
run_test "createObjectnessBING" {
    set handle [::opencv::saliency::createObjectnessBING]
    if {![string match "objectness_*" $handle]} {error "Invalid handle format"}
}

;# Test: info (should return error)
run_test "info skeleton" {
    if {[catch {::opencv::saliency::info} result]} {
        if {![string match *skeleton* $result]} {error "Unexpected error message: $result"}
    } else {
        error "info should fail with skeleton message"
    }
}

;# Test: spectralResidualComputeSaliency argument validation
run_test "spectralResidualComputeSaliency missing args" {
    set handle [::opencv::saliency::createSpectralResidual]
    if {![catch {::opencv::saliency::spectralResidualComputeSaliency -handle $handle} result]} {
        error "Should fail with missing -input argument"
    }
}

;# Test: fineGrainedComputeSaliency argument validation
run_test "fineGrainedComputeSaliency missing args" {
    set handle [::opencv::saliency::createFineGrained]
    if {![catch {::opencv::saliency::fineGrainedComputeSaliency -handle $handle} result]} {
        error "Should fail with missing -input argument"
    }
}

;# Test: motionBinWangApr2014ComputeSaliency argument validation
run_test "motionBinWangApr2014ComputeSaliency missing args" {
    set handle [::opencv::saliency::createMotionBinWangApr2014]
    if {![catch {::opencv::saliency::motionBinWangApr2014ComputeSaliency -handle $handle} result]} {
        error "Should fail with missing -input argument"
    }
}

;# Test: objectnessBINGComputeSaliency argument validation
run_test "objectnessBINGComputeSaliency missing args" {
    set handle [::opencv::saliency::createObjectnessBING]
    if {![catch {::opencv::saliency::objectnessBINGComputeSaliency -handle $handle} result]} {
        error "Should fail with missing -input argument"
    }
}

;# Test: spectralResidualComputeBinaryMap argument validation
run_test "spectralResidualComputeBinaryMap missing args" {
    set handle [::opencv::saliency::createSpectralResidual]
    if {![catch {::opencv::saliency::spectralResidualComputeBinaryMap -handle $handle} result]} {
        error "Should fail with missing -saliencyMap argument"
    }
}

;# Test: fineGrainedComputeBinaryMap argument validation
run_test "fineGrainedComputeBinaryMap missing args" {
    set handle [::opencv::saliency::createFineGrained]
    if {![catch {::opencv::saliency::fineGrainedComputeBinaryMap -handle $handle} result]} {
        error "Should fail with missing -saliencyMap argument"
    }
}

;# Test: objectnessBINGSetTrainingPath argument validation
run_test "objectnessBINGSetTrainingPath missing args" {
    set handle [::opencv::saliency::createObjectnessBING]
    if {![catch {::opencv::saliency::objectnessBINGSetTrainingPath -handle $handle} result]} {
        error "Should fail with missing -trainingPath argument"
    }
}

;# Test: objectnessBINGSetBBResDir argument validation
run_test "objectnessBINGSetBBResDir missing args" {
    set handle [::opencv::saliency::createObjectnessBING]
    if {![catch {::opencv::saliency::objectnessBINGSetBBResDir -handle $handle} result]} {
        error "Should fail with missing -resultsDir argument"
    }
}

;# Test: objectnessBINGGetObjectnessValues argument validation
run_test "objectnessBINGGetObjectnessValues missing args" {
    if {![catch {::opencv::saliency::objectnessBINGGetObjectnessValues} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: motionBinWangApr2014SetImagesize argument validation
run_test "motionBinWangApr2014SetImagesize missing args" {
    set handle [::opencv::saliency::createMotionBinWangApr2014]
    if {![catch {::opencv::saliency::motionBinWangApr2014SetImagesize -handle $handle} result]} {
        error "Should fail with missing -width and -height arguments"
    }
}

;# Test: stubbed/unavailable commands return error
foreach cmd {motionBinWangApr2014SetTrainingPath motionBinWangApr2014SetVarThreshold motionBinWangApr2014SetVarSigma motionBinWangApr2014SetVarAlpha motionBinWangApr2014SetVarBeta motionBinWangApr2014SetVarMinArea motionBinWangApr2014SetVarMaxArea} {
    run_test "$cmd returns error" {
        set handle [::opencv::saliency::createMotionBinWangApr2014]
        if {![catch {eval ::opencv::saliency::$cmd -handle $handle} result]} {
            error "$cmd should return error"
        }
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