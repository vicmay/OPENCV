#!/usr/bin/env tclsh

;# Test script for TCL OpenCV dnn module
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

puts "Starting TCL OpenCV dnn module tests..."
puts "========================================"

;# Test: dnnReadNet argument validation
run_test "dnnReadNet missing args" {
    if {![catch {::opencv::dnn::readNet} result]} {
        error "Should fail with missing -model argument"
    }
}

;# Test: dnnSetInput argument validation
run_test "dnnSetInput missing args" {
    if {![catch {::opencv::dnn::setInput} result]} {
        error "Should fail with missing -net and -blob arguments"
    }
}

;# Test: dnnForward argument validation
run_test "dnnForward missing args" {
    if {![catch {::opencv::dnn::forward} result]} {
        error "Should fail with missing -net argument"
    }
}

;# Test: dnnGetLayerNames argument validation
run_test "dnnGetLayerNames missing args" {
    if {![catch {::opencv::dnn::getLayerNames} result]} {
        error "Should fail with missing -net argument"
    }
}

;# Test: dnnGetUnconnectedOutLayers argument validation
run_test "dnnGetUnconnectedOutLayers missing args" {
    if {![catch {::opencv::dnn::getUnconnectedOutLayers} result]} {
        error "Should fail with missing -net argument"
    }
}

;# Test: dnnSetPreferableBackend argument validation
run_test "dnnSetPreferableBackend missing args" {
    if {![catch {::opencv::dnn::setPreferableBackend} result]} {
        error "Should fail with missing -net and -backendId arguments"
    }
}

;# Test: dnnSetPreferableTarget argument validation
run_test "dnnSetPreferableTarget missing args" {
    if {![catch {::opencv::dnn::setPreferableTarget} result]} {
        error "Should fail with missing -net and -targetId arguments"
    }
}

;# Test: dnnBlobFromImage argument validation
run_test "dnnBlobFromImage missing args" {
    if {![catch {::opencv::dnn::blobFromImage} result]} {
        error "Should fail with missing -image argument"
    }
}

;# Test: dnnBlobFromImages argument validation
run_test "dnnBlobFromImages missing args" {
    if {![catch {::opencv::dnn::blobFromImages} result]} {
        error "Should fail with missing -images argument"
    }
}

;# Test: dnnReadNetFromCaffe argument validation
run_test "dnnReadNetFromCaffe missing args" {
    if {![catch {::opencv::dnn::readNetFromCaffe} result]} {
        error "Should fail with missing -prototxt argument"
    }
}

;# Test: dnnReadNetFromTensorflow argument validation
run_test "dnnReadNetFromTensorflow missing args" {
    if {![catch {::opencv::dnn::readNetFromTensorflow} result]} {
        error "Should fail with missing -model argument"
    }
}

;# Test: dnnReadNetFromONNX argument validation
run_test "dnnReadNetFromONNX missing args" {
    if {![catch {::opencv::dnn::readNetFromONNX} result]} {
        error "Should fail with missing -onnx argument"
    }
}

;# Test: dnnReadNetFromDarknet argument validation
run_test "dnnReadNetFromDarknet missing args" {
    if {![catch {::opencv::dnn::readNetFromDarknet} result]} {
        error "Should fail with missing -cfg argument"
    }
}

;# Test: dnnGetLayer argument validation
run_test "dnnGetLayer missing args" {
    if {![catch {::opencv::dnn::getLayer} result]} {
        error "Should fail with missing -net and -layerId arguments"
    }
}

;# Test: dnnGetPerfProfile argument validation
run_test "dnnGetPerfProfile missing args" {
    if {![catch {::opencv::dnn::getPerfProfile} result]} {
        error "Should fail with missing -net argument"
    }
}

;# Test: dnnSetInputShape argument validation
run_test "dnnSetInputShape missing args" {
    if {![catch {::opencv::dnn::setInputShape} result]} {
        error "Should fail with missing -net and -inputShape arguments"
    }
}

;# Test: dnnSetHalideScheduler argument validation
run_test "dnnSetHalideScheduler missing args" {
    if {![catch {::opencv::dnn::setHalideScheduler} result]} {
        error "Should fail with missing -net and -scheduler arguments"
    }
}

;# Test: dnnGetParam argument validation
run_test "dnnGetParam missing args" {
    if {![catch {::opencv::dnn::getParam} result]} {
        error "Should fail with missing -net, -layer, and -paramId arguments"
    }
}

;# Test: dnnSetParam argument validation
run_test "dnnSetParam missing args" {
    if {![catch {::opencv::dnn::setParam} result]} {
        error "Should fail with missing -net, -layer, -paramId, and -param arguments"
    }
}

;# Test: dnnGetFLOPS argument validation
run_test "dnnGetFLOPS missing args" {
    if {![catch {::opencv::dnn::getFLOPS} result]} {
        error "Should fail with missing -net argument"
    }
}

;# Test: dnnNetEmpty argument validation
run_test "dnnNetEmpty missing args" {
    if {![catch {::opencv::dnn::netEmpty} result]} {
        error "Should fail with missing -net argument"
    }
}

;# Test: dnnNetDump argument validation
run_test "dnnNetDump missing args" {
    if {![catch {::opencv::dnn::netDump} result]} {
        error "Should fail with missing -net argument"
    }
}

puts "========================================"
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