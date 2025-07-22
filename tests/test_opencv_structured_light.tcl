#!/usr/bin/env tclsh
;# Test script for TCL OpenCV structuredLight module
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
puts "Starting TCL OpenCV structuredLight module tests..."

;# Test: createGrayCodePattern missing params
run_test "createGrayCodePattern missing params" {
    if {![catch {::opencv::structuredLight::createGrayCodePattern} result]} {
        error "Should fail with missing -params argument"
    }
}
;# Test: createGrayCodePattern handle
run_test "createGrayCodePattern handle" {
    set params [dict create width 640 height 480]
    set handle [::opencv::structuredLight::createGrayCodePattern -params $params]
    if {![string match "graycode_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createSinusoidalPattern handle
run_test "createSinusoidalPattern handle" {
    set params [dict create width 640 height 480]
    set handle [::opencv::structuredLight::createSinusoidalPattern -params $params]
    if {![string match "sinusoidal_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: grayCodePatternGenerate missing args
run_test "grayCodePatternGenerate missing args" {
    if {![catch {::opencv::structuredLight::grayCodePatternGenerate} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: sinusoidalPatternGenerate missing args
run_test "sinusoidalPatternGenerate missing args" {
    if {![catch {::opencv::structuredLight::sinusoidalPatternGenerate} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: grayCodePatternSetWhiteThreshold missing args
run_test "grayCodePatternSetWhiteThreshold missing args" {
    if {![catch {::opencv::structuredLight::grayCodePatternSetWhiteThreshold} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: grayCodePatternSetBlackThreshold missing args
run_test "grayCodePatternSetBlackThreshold missing args" {
    if {![catch {::opencv::structuredLight::grayCodePatternSetBlackThreshold} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: grayCodePatternGetImagesForShadowMasks missing args
run_test "grayCodePatternGetImagesForShadowMasks missing args" {
    if {![catch {::opencv::structuredLight::grayCodePatternGetImagesForShadowMasks} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: sinusoidalPatternUnwrapPhaseMap missing args
run_test "sinusoidalPatternUnwrapPhaseMap missing args" {
    if {![catch {::opencv::structuredLight::sinusoidalPatternUnwrapPhaseMap} result]} {
        error "Should fail with missing required arguments"
    }
}
;# Test: grayCodePatternRelease missing args
run_test "grayCodePatternRelease missing args" {
    if {![catch {::opencv::structuredLight::grayCodePatternRelease} result]} {
        error "Should fail with missing -handle argument"
    }
}
;# Test: sinusoidalPatternRelease missing args
run_test "sinusoidalPatternRelease missing args" {
    if {![catch {::opencv::structuredLight::sinusoidalPatternRelease} result]} {
        error "Should fail with missing -handle argument"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 