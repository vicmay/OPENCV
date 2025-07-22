#!/usr/bin/env tclsh
;# Test script for TCL OpenCV objdetect module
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
puts "Starting TCL OpenCV objdetect module tests..."

;# Test: hogCreate handle
run_test "hogCreate handle" {
    set handle [::opencv::objdetect::hogCreate]
    if {![string match "hog_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: qrCodeCreate handle
run_test "qrCodeCreate handle" {
    set handle [::opencv::objdetect::qrCodeCreate]
    if {![string match "qr_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: hogSetSvmDetector missing args
run_test "hogSetSvmDetector missing args" {
    if {![catch {::opencv::objdetect::hogSetSvmDetector} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: hogDetect missing args
run_test "hogDetect missing args" {
    if {![catch {::opencv::objdetect::hogDetect} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: hogDetectMultiScale missing args
run_test "hogDetectMultiScale missing args" {
    if {![catch {::opencv::objdetect::hogDetectMultiScale} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: qrCodeDetect missing args
run_test "qrCodeDetect missing args" {
    if {![catch {::opencv::objdetect::qrCodeDetect} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: qrCodeDecode missing args
run_test "qrCodeDecode missing args" {
    if {![catch {::opencv::objdetect::qrCodeDecode} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: qrCodeDetectAndDecode missing args
run_test "qrCodeDetectAndDecode missing args" {
    if {![catch {::opencv::objdetect::qrCodeDetectAndDecode} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: groupRectangles missing args
run_test "groupRectangles missing args" {
    if {![catch {::opencv::objdetect::groupRectangles} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: detectMultiScale missing args
run_test "detectMultiScale missing args" {
    if {![catch {::opencv::objdetect::detectMultiScale} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: detectMultiScaleAdv missing args
run_test "detectMultiScaleAdv missing args" {
    if {![catch {::opencv::objdetect::detectMultiScaleAdv} result]} {
        error "Should fail with missing arguments"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 