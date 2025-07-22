#!/usr/bin/env tclsh

;# Test script for TCL OpenCV xphoto module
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

puts "Starting TCL OpenCV xphoto module tests..."
puts "==========================================="

;# Test: bm3dDenoising argument validation
run_test "bm3dDenoising missing args" {
    if {![catch {::opencv::xphoto::bm3dDenoising} result]} {
        error "Should fail with missing src and dst arguments"
    }
}

;# Test: dctDenoising argument validation
run_test "dctDenoising missing args" {
    if {![catch {::opencv::xphoto::dctDenoising} result]} {
        error "Should fail with missing src, dst, and sigma arguments"
    }
}

;# Test: inpaint argument validation
run_test "inpaint missing args" {
    if {![catch {::opencv::xphoto::inpaint} result]} {
        error "Should fail with missing src, mask, dst, and -algorithmType arguments"
    }
}

;# Test: oilPainting argument validation
run_test "oilPainting missing args" {
    if {![catch {::opencv::xphoto::oilPainting} result]} {
        error "Should fail with missing src, dst, size, and dynRatio arguments"
    }
}

;# Test: applyChannelGains argument validation
run_test "applyChannelGains missing args" {
    if {![catch {::opencv::xphoto::applyChannelGains} result]} {
        error "Should fail with missing src, dst, gainB, gainG, and gainR arguments"
    }
}

;# Test: createSimpleWB
run_test "createSimpleWB" {
    set handle [::opencv::xphoto::createSimpleWB]
    if {![string match "wb_simple_*" $handle]} {error "Invalid SimpleWB handle format"}
}

;# Test: createGrayworldWB
run_test "createGrayworldWB" {
    set handle [::opencv::xphoto::createGrayworldWB]
    if {![string match "wb_grayworld_*" $handle]} {error "Invalid GrayworldWB handle format"}
}

;# Test: createLearningBasedWB
run_test "createLearningBasedWB" {
    set handle [::opencv::xphoto::createLearningBasedWB]
    if {![string match "wb_learning_*" $handle]} {error "Invalid LearningBasedWB handle format"}
}

;# Test: whiteBalancerBalanceWhite argument validation
run_test "whiteBalancerBalanceWhite missing args" {
    set handle [::opencv::xphoto::createSimpleWB]
    if {![catch {::opencv::xphoto::whiteBalancerBalanceWhite $handle} result]} {
        error "Should fail with missing src argument"
    }
}

;# Test: tonemapDurandProcess argument validation
run_test "tonemapDurandProcess missing args" {
    if {![catch {::opencv::xphoto::tonemapDurandProcess} result]} {
        error "Should fail with missing handle and src arguments"
    }
}

puts "==========================================="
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