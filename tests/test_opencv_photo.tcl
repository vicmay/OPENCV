#!/usr/bin/env tclsh
;# Test script for TCL OpenCV photo module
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
puts "Starting TCL OpenCV photo module tests..."

;# Test: createMergeDebevec handle
run_test "createMergeDebevec handle" {
    set handle [::opencv::photo::createMergeDebevec]
    if {![string match "debevec_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createMergeRobertson handle
run_test "createMergeRobertson handle" {
    set handle [::opencv::photo::createMergeRobertson]
    if {![string match "robertson_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createTonemap handle
run_test "createTonemap handle" {
    set handle [::opencv::photo::createTonemap]
    if {![string match "tonemap_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createTonemapDrago handle
run_test "createTonemapDrago handle" {
    set handle [::opencv::photo::createTonemapDrago]
    if {![string match "tonemapdrago_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createTonemapMantiuk handle
run_test "createTonemapMantiuk handle" {
    set handle [::opencv::photo::createTonemapMantiuk]
    if {![string match "tonemapmantiuk_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createTonemapReinhard handle
run_test "createTonemapReinhard handle" {
    set handle [::opencv::photo::createTonemapReinhard]
    if {![string match "tonemapreinhard_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createAlignMTB handle
run_test "createAlignMTB handle" {
    set handle [::opencv::photo::createAlignMTB]
    if {![string match "alignmtb_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createCalibrateDebevec handle
run_test "createCalibrateDebevec handle" {
    set handle [::opencv::photo::createCalibrateDebevec]
    if {![string match "calibratedebevec_*" $handle]} {error "Invalid handle format: $handle"}
}
;# Test: createCalibrateRobertson handle
run_test "createCalibrateRobertson handle" {
    set handle [::opencv::photo::createCalibrateRobertson]
    if {![string match "calibraterobertson_*" $handle]} {error "Invalid handle format: $handle"}
}

;# Test: fastNlMeansDenoising missing args
run_test "fastNlMeansDenoising missing args" {
    if {![catch {::opencv::photo::fastNlMeansDenoising} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: fastNlMeansDenoisingColored missing args
run_test "fastNlMeansDenoisingColored missing args" {
    if {![catch {::opencv::photo::fastNlMeansDenoisingColored} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: fastNlMeansDenoisingMulti missing args
run_test "fastNlMeansDenoisingMulti missing args" {
    if {![catch {::opencv::photo::fastNlMeansDenoisingMulti} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: fastNlMeansDenoisingColoredMulti missing args
run_test "fastNlMeansDenoisingColoredMulti missing args" {
    if {![catch {::opencv::photo::fastNlMeansDenoisingColoredMulti} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: denoiseTvl1 missing args
run_test "denoiseTvl1 missing args" {
    if {![catch {::opencv::photo::denoiseTvl1} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: inpaint missing args
run_test "inpaint missing args" {
    if {![catch {::opencv::photo::inpaint} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: seamlessClone missing args
run_test "seamlessClone missing args" {
    if {![catch {::opencv::photo::seamlessClone} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: colorChange missing args
run_test "colorChange missing args" {
    if {![catch {::opencv::photo::colorChange} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: illuminationChange missing args
run_test "illuminationChange missing args" {
    if {![catch {::opencv::photo::illuminationChange} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: textureFlattening missing args
run_test "textureFlattening missing args" {
    if {![catch {::opencv::photo::textureFlattening} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: pencilSketch missing args
run_test "pencilSketch missing args" {
    if {![catch {::opencv::photo::pencilSketch} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: stylization missing args
run_test "stylization missing args" {
    if {![catch {::opencv::photo::stylization} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: decolor missing args
run_test "decolor missing args" {
    if {![catch {::opencv::photo::decolor} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: detailEnhance missing args
run_test "detailEnhance missing args" {
    if {![catch {::opencv::photo::detailEnhance} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: edgePreservingFilter missing args
run_test "edgePreservingFilter missing args" {
    if {![catch {::opencv::photo::edgePreservingFilter} result]} {
        error "Should fail with missing arguments"
    }
}
;# Test: createMergeMertens stub
run_test "createMergeMertens stub" {
    if {[catch {::opencv::photo::createMergeMertens} result]} {
        if {![string match *not*implemented* $result]} {error "Unexpected error message: $result"}
    } else {
        error "createMergeMertens should fail with not implemented"
    }
}
puts "Tests completed: $test_count, Passed: $passed_count, Failed: $failed_count" 