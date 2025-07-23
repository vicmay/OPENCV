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

;# Test: remap missing args
run_test "remap missing args" {
    if {![catch {::opencv::imgproc::remap} result]} {
        error "Should fail with missing -src, -map1, -map2, and -interpolation arguments"
    }
}

;# Test: filter2D missing args
run_test "filter2D missing args" {
    if {![catch {::opencv::imgproc::filter2D} result]} {
        error "Should fail with missing -src, -kernel, and -ddepth arguments"
    }
}

;# Test: sepFilter2D missing args
run_test "sepFilter2D missing args" {
    if {![catch {::opencv::imgproc::sepFilter2D} result]} {
        error "Should fail with missing -src, -kernelX, -kernelY, and -ddepth arguments"
    }
}

;# Test: boxFilter missing args
run_test "boxFilter missing args" {
    if {![catch {::opencv::imgproc::boxFilter} result]} {
        error "Should fail with missing -src, -ksizeX, and -ksizeY arguments"
    }
}

;# Test: bilateralFilter missing args
run_test "bilateralFilter missing args" {
    if {![catch {::opencv::imgproc::bilateralFilter} result]} {
        error "Should fail with missing -src, -d, -sigmaColor, and -sigmaSpace arguments"
    }
}

;# Test: pyrUp missing args
run_test "pyrUp missing args" {
    if {![catch {::opencv::imgproc::pyrUp} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: pyrDown missing args
run_test "pyrDown missing args" {
    if {![catch {::opencv::imgproc::pyrDown} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: findContours missing args
run_test "findContours missing args" {
    if {![catch {::opencv::imgproc::findContours} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: moments missing args
run_test "moments missing args" {
    if {![catch {::opencv::imgproc::moments} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: HoughLines missing args
run_test "HoughLines missing args" {
    if {![catch {::opencv::imgproc::HoughLines} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: matchTemplate missing args
run_test "matchTemplate missing args" {
    if {![catch {::opencv::imgproc::matchTemplate} result]} {
        error "Should fail with missing -src, -templ, and -method arguments"
    }
}

;# Test: connectedComponents missing args
run_test "connectedComponents missing args" {
    if {![catch {::opencv::imgproc::connectedComponents} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: connectedComponentsWithStats missing args
run_test "connectedComponentsWithStats missing args" {
    if {![catch {::opencv::imgproc::connectedComponentsWithStats} result]} {
        error "Should fail with missing -image argument"
    }
}

;# Test: drawContours missing args
run_test "drawContours missing args" {
    if {![catch {::opencv::imgproc::drawContours} result]} {
        error "Should fail with missing -src, -contours, -hierarchy, -color, and -thickness arguments"
    }
}

;# Test: approxPolyDP missing args
run_test "approxPolyDP missing args" {
    if {![catch {::opencv::imgproc::approxPolyDP} result]} {
        error "Should fail with missing -contours and -epsilon arguments"
    }
}

;# Test: arcLength missing args
run_test "arcLength missing args" {
    if {![catch {::opencv::imgproc::arcLength} result]} {
        error "Should fail with missing -contours argument"
    }
}

;# Test: boundingRect missing args
run_test "boundingRect missing args" {
    if {![catch {::opencv::imgproc::boundingRect} result]} {
        error "Should fail with missing -contours argument"
    }
}

;# Test: HuMoments missing args
run_test "HuMoments missing args" {
    if {![catch {::opencv::imgproc::HuMoments} result]} {
        error "Should fail with missing -moments argument"
    }
}

;# Test: minEnclosingCircle missing args
run_test "minEnclosingCircle missing args" {
    if {![catch {::opencv::imgproc::minEnclosingCircle} result]} {
        error "Should fail with missing -points argument"
    }
}

;# Test: fitEllipse missing args
run_test "fitEllipse missing args" {
    if {![catch {::opencv::imgproc::fitEllipse} result]} {
        error "Should fail with missing -points argument"
    }
}

;# Test: HoughCircles missing args
run_test "HoughCircles missing args" {
    if {![catch {::opencv::imgproc::HoughCircles} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: fitLine missing args
run_test "fitLine missing args" {
    if {![catch {::opencv::imgproc::fitLine} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: convexHull missing args
run_test "convexHull missing args" {
    if {![catch {::opencv::imgproc::convexHull} result]} {
        error "Should fail with missing -points argument"
    }
}

;# Test: pointPolygonTest missing args
run_test "pointPolygonTest missing args" {
    if {![catch {::opencv::imgproc::pointPolygonTest} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: findNonZero missing args
run_test "findNonZero missing args" {
    if {![catch {::opencv::imgproc::findNonZero} result]} {
        error "Should fail with missing -image argument"
    }
}

;# Test: grabCut missing args
run_test "grabCut missing args" {
    if {![catch {::opencv::imgproc::grabCut} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: floodFill missing args
run_test "floodFill missing args" {
    if {![catch {::opencv::imgproc::floodFill} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: convexityDefects missing args
run_test "convexityDefects missing args" {
    if {![catch {::opencv::imgproc::convexityDefects} result]} {
        error "Should fail with missing required arguments"
    }
}

;# Test: not implemented commands return error
foreach cmd {Remap Filter2D SepFilter2D BoxFilter BilateralFilter PyrUp PyrDown FindContours Moments HoughLines MatchTemplate ConnectedComponents DrawContours ApproxPolyDP ArcLength BoundingRect HuMoments MinEnclosingCircle FitEllipse HoughCircles FitLine ConvexHull HoughLinesP PointPolygonTest ConnectedComponentsWithStats FindNonZero GrabCut FloodFill ConvexityDefects} {
    if {[llength [info commands opencv::imgproc::$cmd]]} {
        run_test "$cmd not implemented" "
            if {![catch {eval opencv::imgproc::$cmd} result]} {
                error \"$cmd should return error\"
            }
            puts \"DEBUG: $cmd result was: '$result'\"
            if {![string match -nocase {*not implemented*} $result]} {
                error \"$cmd should return 'not implemented' error\"
            }
        "
    } else {
        puts "Skipping $cmd: not registered"
    }
}

run_test "HoughLinesP missing args" {
    if {![catch {::opencv::imgproc::HoughLinesP} result]} {
        error "Should fail with missing required arguments"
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