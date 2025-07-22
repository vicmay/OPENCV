#!/usr/bin/env tclsh

;# Test script for TCL OpenCV imgproc module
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

puts "Starting TCL OpenCV imgproc module tests..."
puts "============================================"

;# Test: blur argument validation
run_test "blur missing args" {
    if {![catch {::opencv::imgproc::blur} result]} {
        error "Should fail with missing -src, -ksizeX, -ksizeY arguments"
    }
}

;# Test: GaussianBlur argument validation
run_test "GaussianBlur missing args" {
    if {![catch {::opencv::imgproc::GaussianBlur} result]} {
        error "Should fail with missing -src, -ksizeX, -ksizeY, -sigmaX arguments"
    }
}

;# Test: medianBlur argument validation
run_test "medianBlur missing args" {
    if {![catch {::opencv::imgproc::medianBlur} result]} {
        error "Should fail with missing -src and -ksize arguments"
    }
}

;# Test: erode argument validation
run_test "erode missing args" {
    if {![catch {::opencv::imgproc::erode} result]} {
        error "Should fail with missing -src and -kernel arguments"
    }
}

;# Test: dilate argument validation
run_test "dilate missing args" {
    if {![catch {::opencv::imgproc::dilate} result]} {
        error "Should fail with missing -src and -kernel arguments"
    }
}

;# Test: morphologyEx argument validation
run_test "morphologyEx missing args" {
    if {![catch {::opencv::imgproc::morphologyEx} result]} {
        error "Should fail with missing -src, -op, and -kernel arguments"
    }
}

;# Test: threshold argument validation
run_test "threshold missing args" {
    if {![catch {::opencv::imgproc::threshold} result]} {
        error "Should fail with missing -src, -thresh, and -maxval arguments"
    }
}

;# Test: adaptiveThreshold argument validation
run_test "adaptiveThreshold missing args" {
    if {![catch {::opencv::imgproc::adaptiveThreshold} result]} {
        error "Should fail with missing -src, -maxValue, -adaptiveMethod, -thresholdType, -blockSize, and -C arguments"
    }
}

;# Test: canny argument validation
run_test "canny missing args" {
    if {![catch {::opencv::imgproc::Canny} result]} {
        error "Should fail with missing -src, -threshold1, and -threshold2 arguments"
    }
}

;# Test: sobel argument validation
run_test "sobel missing args" {
    if {![catch {::opencv::imgproc::Sobel} result]} {
        error "Should fail with missing -src, -ddepth, -dx, and -dy arguments"
    }
}

;# Test: laplacian argument validation
run_test "laplacian missing args" {
    if {![catch {::opencv::imgproc::Laplacian} result]} {
        error "Should fail with missing -src and -ddepth arguments"
    }
}

;# Test: scharr argument validation
run_test "scharr missing args" {
    if {![catch {::opencv::imgproc::Scharr} result]} {
        error "Should fail with missing -src, -ddepth, -dx, and -dy arguments"
    }
}

;# Test: equalizeHist argument validation
run_test "equalizeHist missing args" {
    if {![catch {::opencv::imgproc::equalizeHist} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: cvtColor argument validation
run_test "cvtColor missing args" {
    if {![catch {::opencv::imgproc::cvtColor} result]} {
        error "Should fail with missing -src and -code arguments"
    }
}

;# Test: resize argument validation
run_test "resize missing args" {
    if {![catch {::opencv::imgproc::resize} result]} {
        error "Should fail with missing -src and -dsize arguments"
    }
}

;# Test: warpAffine argument validation
run_test "warpAffine missing args" {
    if {![catch {::opencv::imgproc::warpAffine} result]} {
        error "Should fail with missing -src, -M, and -dsize arguments"
    }
}

;# Test: warpPerspective argument validation
run_test "warpPerspective missing args" {
    if {![catch {::opencv::imgproc::warpPerspective} result]} {
        error "Should fail with missing -src, -M, and -dsize arguments"
    }
}

;# Test: getAffineTransform argument validation
run_test "getAffineTransform missing args" {
    if {![catch {::opencv::imgproc::getAffineTransform} result]} {
        error "Should fail with missing -src and -dst arguments"
    }
}

;# Test: getPerspectiveTransform argument validation
run_test "getPerspectiveTransform missing args" {
    if {![catch {::opencv::imgproc::getPerspectiveTransform} result]} {
        error "Should fail with missing -src and -dst arguments"
    }
}

;# Test: getRotationMatrix2D argument validation
run_test "getRotationMatrix2D missing args" {
    if {![catch {::opencv::imgproc::getRotationMatrix2D} result]} {
        error "Should fail with missing -center, -angle, and -scale arguments"
    }
}

;# Test: not implemented commands return error
foreach cmd {Remap Filter2D SepFilter2D BoxFilter BilateralFilter PyrUp PyrDown FindContours Moments HoughLines MatchTemplate ConnectedComponents DrawContours ApproxPolyDP ArcLength BoundingRect HuMoments MinEnclosingCircle FitEllipse HoughCircles FitLine ConvexHull HoughLinesP PointPolygonTest ConnectedComponentsWithStats FindNonZero GrabCut FloodFill ConvexityDefects} {
    run_test "$cmd not implemented" {
        if {![catch {eval ::opencv::imgproc::$cmd} result]} {
            error "$cmd should return error"
        }
        if {![string match *not implemented* $result]} {
            error "$cmd should return 'not implemented' error"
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