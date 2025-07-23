#!/usr/bin/env tclsh
;# Test script for TCL OpenCV ximgproc module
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
puts "Starting TCL OpenCV ximgproc module tests..."

;# Test: niBlackThreshold missing args
run_test "niBlackThreshold missing args" {
    if {![catch {::opencv::ximgproc::niBlackThreshold} result]} {
        error "Should fail with missing required parameters"
    }
}
;# Test: thinning missing args
run_test "thinning missing args" {
    if {![catch {::opencv::ximgproc::thinning} result]} {
        error "Should fail with missing -src"
    }
}
;# Test: anisotropicDiffusion missing args
run_test "anisotropicDiffusion missing args" {
    if {![catch {::opencv::ximgproc::anisotropicDiffusion} result]} {
        error "Should fail with missing required parameters"
    }
}
;# Test: dtFilter missing args
run_test "dtFilter missing args" {
    if {![catch {::opencv::ximgproc::dtFilter} result]} {
        error "Should fail with missing required parameters"
    }
}
;# Test: guidedFilter missing args
run_test "guidedFilter missing args" {
    if {![catch {::opencv::ximgproc::guidedFilter} result]} {
        error "Should fail with missing required parameters"
    }
}
;# Test: amFilter missing args
run_test "amFilter missing args" {
    if {![catch {::opencv::ximgproc::amFilter} result]} {
        error "Should fail with missing required parameters"
    }
}
;# Test: createSuperpixelSlic missing args
run_test "createSuperpixelSlic missing args" {
    if {![catch {::opencv::ximgproc::createSuperpixelSlic} result]} {
        error "Should fail with missing -image"
    }
}
;# Test: superpixelSlicIterate missing args
run_test "superpixelSlicIterate missing args" {
    if {![catch {::opencv::ximgproc::superpixelSlicIterate} result]} {
        error "Should fail with missing -handle"
    }
}
;# Test: createEdgeBoxes missing args
run_test "createEdgeBoxes missing args" {
    if {![catch {::opencv::ximgproc::createEdgeBoxes} result]} {
        error "Should fail with missing required parameters"
    }
}
;# Test: edgeBoxesSetParams missing args
run_test "edgeBoxesSetParams missing args" {
    if {![catch {::opencv::ximgproc::edgeBoxesSetParams} result]} {
        error "Should fail with missing required parameters"
    }
}
;# Test: createStructuredEdgeDetection missing args
run_test "createStructuredEdgeDetection missing args" {
    if {![catch {::opencv::ximgproc::createStructuredEdgeDetection} result]} {
        error "Should fail with missing -modelFilename"
    }
}
;# Test: fastLineDetectorDetect missing args
run_test "fastLineDetectorDetect missing args" {
    if {![catch {::opencv::ximgproc::fastLineDetectorDetect} result]} {
        error "Should fail with missing required parameters"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 