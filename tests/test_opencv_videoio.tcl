#!/usr/bin/env tclsh
;# Test script for TCL OpenCV videoio module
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
puts "Starting TCL OpenCV videoio module tests..."

;# Test: VideoCaptureCreate missing args
run_test "VideoCaptureCreate missing args" {
    if {![catch {::opencv::videoio::VideoCaptureCreate} result]} {
        error "Should fail with missing -source argument"
    }
}
;# Test: VideoCaptureCreate invalid source
run_test "VideoCaptureCreate invalid source" {
    if {![catch {::opencv::videoio::VideoCaptureCreate -source "nonexistent.mp4"} result]} {
        error "Should fail to open invalid video source"
    }
}
;# Test: VideoWriterCreate missing args
run_test "VideoWriterCreate missing args" {
    if {![catch {::opencv::videoio::VideoWriterCreate} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: VideoCaptureIsOpened missing args
run_test "VideoCaptureIsOpened missing args" {
    if {![catch {::opencv::videoio::VideoCaptureIsOpened} result]} {
        error "Should fail with missing -cap_handle argument"
    }
}
;# Test: VideoCaptureGet missing args
run_test "VideoCaptureGet missing args" {
    if {![catch {::opencv::videoio::VideoCaptureGet} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: VideoCaptureSet missing args
run_test "VideoCaptureSet missing args" {
    if {![catch {::opencv::videoio::VideoCaptureSet} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: VideoCaptureGrab missing args
run_test "VideoCaptureGrab missing args" {
    if {![catch {::opencv::videoio::VideoCaptureGrab} result]} {
        error "Should fail with missing -cap_handle argument"
    }
}
;# Test: VideoCaptureRetrieve missing args
run_test "VideoCaptureRetrieve missing args" {
    if {![catch {::opencv::videoio::VideoCaptureRetrieve} result]} {
        error "Should fail with missing -cap_handle argument"
    }
}
;# Test: VideoCaptureOpen missing args
run_test "VideoCaptureOpen missing args" {
    if {![catch {::opencv::videoio::VideoCaptureOpen} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: VideoCaptureGetBackendName missing args
run_test "VideoCaptureGetBackendName missing args" {
    if {![catch {::opencv::videoio::VideoCaptureGetBackendName} result]} {
        error "Should fail with missing -cap_handle argument"
    }
}
;# Test: VideoCaptureSetExceptionMode missing args
run_test "VideoCaptureSetExceptionMode missing args" {
    if {![catch {::opencv::videoio::VideoCaptureSetExceptionMode} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: VideoCaptureGetExceptionMode missing args
run_test "VideoCaptureGetExceptionMode missing args" {
    if {![catch {::opencv::videoio::VideoCaptureGetExceptionMode} result]} {
        error "Should fail with missing -cap_handle argument"
    }
}
;# Test: VideoWriterWrite missing args
run_test "VideoWriterWrite missing args" {
    if {![catch {::opencv::videoio::VideoWriterWrite} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: VideoWriterRelease missing args
run_test "VideoWriterRelease missing args" {
    if {![catch {::opencv::videoio::VideoWriterRelease} result]} {
        error "Should fail with missing -writer_handle argument"
    }
}
;# Test: VideoWriterIsOpened missing args
run_test "VideoWriterIsOpened missing args" {
    if {![catch {::opencv::videoio::VideoWriterIsOpened} result]} {
        error "Should fail with missing -writer_handle argument"
    }
}
;# Test: VideoWriterOpen missing args
run_test "VideoWriterOpen missing args" {
    if {![catch {::opencv::videoio::VideoWriterOpen} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: VideoWriterGetBackendName missing args
run_test "VideoWriterGetBackendName missing args" {
    if {![catch {::opencv::videoio::VideoWriterGetBackendName} result]} {
        error "Should fail with missing -writer_handle argument"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 