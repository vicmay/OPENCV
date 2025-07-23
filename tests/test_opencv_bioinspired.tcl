#!/usr/bin/env tclsh

;# Test script for TCL OpenCV bioinspired module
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

puts "Starting TCL OpenCV bioinspired module tests..."
puts "==============================================="

;# Helper: create a retina handle
proc create_retina {} {
    return [::opencv::bioinspired::createRetina -inputSize [list 32 32]]
}

;# Test: createRetina
run_test "createRetina" {
    set handle [create_retina]
    if {![string match "retina_*" $handle]} {error "Invalid handle format"}
}

;# Test: retinaRun argument validation
run_test "retinaRun missing args" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaRun -handle $handle} result]} {
        error "Should fail with missing -input argument"
    }
}

;# Test: retinaGetParvo argument validation
run_test "retinaGetParvo missing args" {
    if {![catch {::opencv::bioinspired::retinaGetParvo} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaGetMagno argument validation
run_test "retinaGetMagno missing args" {
    if {![catch {::opencv::bioinspired::retinaGetMagno} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaClearBuffers argument validation
run_test "retinaClearBuffers missing args" {
    if {![catch {::opencv::bioinspired::retinaClearBuffers} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaGetInputSize argument validation
run_test "retinaGetInputSize missing args" {
    if {![catch {::opencv::bioinspired::retinaGetInputSize} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaGetOutputSize argument validation
run_test "retinaGetOutputSize missing args" {
    if {![catch {::opencv::bioinspired::retinaGetOutputSize} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaPrintSetup argument validation
run_test "retinaPrintSetup missing args" {
    if {![catch {::opencv::bioinspired::retinaPrintSetup} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaGetParameters (stub)
run_test "retinaGetParameters stub" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaGetParameters -handle $handle} result]} {
        error "Should fail with not yet implemented message"
    }
}

;# Test: info (should return error)
run_test "info skeleton" {
    if {[catch {::opencv::bioinspired::info} result]} {
        if {![string match *skeleton* $result]} {error "Unexpected error message: $result"}
    } else {
        error "info should fail with skeleton message"
    }
}

;# Test: retinaApplyFastToneMapping argument validation
run_test "retinaApplyFastToneMapping missing args" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaApplyFastToneMapping -handle $handle} result]} {
        error "Should fail with missing -input argument"
    }
}

;# Test: retinaGetParvoRAW argument validation
run_test "retinaGetParvoRAW missing args" {
    if {![catch {::opencv::bioinspired::retinaGetParvoRAW} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaGetMagnoRAW argument validation
run_test "retinaGetMagnoRAW missing args" {
    if {![catch {::opencv::bioinspired::retinaGetMagnoRAW} result]} {
        error "Should fail with missing -handle argument"
    }
}

;# Test: retinaSetup argument validation
run_test "retinaSetup missing args" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaSetup -handle $handle} result]} {
        error "Should fail with missing -file argument"
    }
}

;# Test: retinaWrite argument validation
run_test "retinaWrite missing args" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaWrite -handle $handle} result]} {
        error "Should fail with missing -file argument"
    }
}

;# Test: retinaActivateContoursProcessing argument validation
run_test "retinaActivateContoursProcessing missing args" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaActivateContoursProcessing -handle $handle} result]} {
        error "Should fail with missing -activate argument"
    }
}

;# Test: retinaActivateMovingContoursProcessing argument validation
run_test "retinaActivateMovingContoursProcessing missing args" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaActivateMovingContoursProcessing -handle $handle} result]} {
        error "Should fail with missing -activate argument"
    }
}

;# Test: retinaSetColorSaturation argument validation
run_test "retinaSetColorSaturation missing args" {
    set handle [create_retina]
    if {![catch {::opencv::bioinspired::retinaSetColorSaturation -handle $handle} result]} {
        error "Should fail with missing -saturate argument"
    }
}

;# Test: retinaSetupOPLandIPLParvoChannel argument validation
run_test "retinaSetupOPLandIPLParvoChannel missing args" {
    set handle [create_retina]
    if {[catch {::opencv::bioinspired::retinaSetupOPLandIPLParvoChannel -handle $handle} result]} {
        puts "  ERROR MSG: $result"
        error "Should not fail with only -handle argument (all others optional)"
    }
}

;# Test: retinaSetupIPLMagnoChannel argument validation
run_test "retinaSetupIPLMagnoChannel missing args" {
    set handle [create_retina]
    if {[catch {::opencv::bioinspired::retinaSetupIPLMagnoChannel -handle $handle} result]} {
        puts "  ERROR MSG: $result"
        error "Should not fail with only -handle argument (all others optional)"
    }
}

puts "==============================================="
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