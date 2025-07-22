#!/usr/bin/env tclsh

;# Test script for TCL OpenCV core module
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

puts "Starting TCL OpenCV core module tests..."
puts "========================================="

;# Test: matCreate argument validation
run_test "matCreate missing args" {
    if {![catch {::opencv::core::matCreate} result]} {
        error "Should fail with missing -rows, -cols, -type arguments"
    }
}

;# Test: matDestroy argument validation
run_test "matDestroy missing args" {
    if {![catch {::opencv::core::matDestroy} result]} {
        error "Should fail with missing -mat argument"
    }
}

;# Test: clone argument validation
run_test "clone missing args" {
    if {![catch {::opencv::core::clone} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: zeros argument validation
run_test "zeros missing args" {
    if {![catch {::opencv::core::zeros} result]} {
        error "Should fail with missing -rows, -cols, -type arguments"
    }
}

;# Test: ones argument validation
run_test "ones missing args" {
    if {![catch {::opencv::core::ones} result]} {
        error "Should fail with missing -rows, -cols, -type arguments"
    }
}

;# Test: eye argument validation
run_test "eye missing args" {
    if {![catch {::opencv::core::eye} result]} {
        error "Should fail with missing -rows, -cols, -type arguments"
    }
}

;# Test: add argument validation
run_test "add missing args" {
    if {![catch {::opencv::core::add} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: subtract argument validation
run_test "subtract missing args" {
    if {![catch {::opencv::core::subtract} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: multiply argument validation
run_test "multiply missing args" {
    if {![catch {::opencv::core::multiply} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: divide argument validation
run_test "divide missing args" {
    if {![catch {::opencv::core::divide} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: absdiff argument validation
run_test "absdiff missing args" {
    if {![catch {::opencv::core::absdiff} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: bitwiseAnd argument validation
run_test "bitwiseAnd missing args" {
    if {![catch {::opencv::core::bitwiseAnd} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: bitwiseOr argument validation
run_test "bitwiseOr missing args" {
    if {![catch {::opencv::core::bitwiseOr} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: bitwiseXor argument validation
run_test "bitwiseXor missing args" {
    if {![catch {::opencv::core::bitwiseXor} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: bitwiseNot argument validation
run_test "bitwiseNot missing args" {
    if {![catch {::opencv::core::bitwiseNot} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: minMaxLoc argument validation
run_test "minMaxLoc missing args" {
    if {![catch {::opencv::core::minMaxLoc} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: transpose argument validation
run_test "transpose missing args" {
    if {![catch {::opencv::core::transpose} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: flip argument validation
run_test "flip missing args" {
    if {![catch {::opencv::core::flip} result]} {
        error "Should fail with missing -src and -flipCode arguments"
    }
}

;# Test: copyTo argument validation
run_test "copyTo missing args" {
    if {![catch {::opencv::core::copyTo} result]} {
        error "Should fail with missing -src and -dst arguments"
    }
}

;# Test: addScalar argument validation
run_test "addScalar missing args" {
    if {![catch {::opencv::core::addScalar} result]} {
        error "Should fail with missing -src and -scalar arguments"
    }
}

;# Test: multiplyScalar argument validation
run_test "multiplyScalar missing args" {
    if {![catch {::opencv::core::multiplyScalar} result]} {
        error "Should fail with missing -src and -scalar arguments"
    }
}

;# Test: dot argument validation
run_test "dot missing args" {
    if {![catch {::opencv::core::dot} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: norm argument validation
run_test "norm missing args" {
    if {![catch {::opencv::core::norm} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: sum argument validation
run_test "sum missing args" {
    if {![catch {::opencv::core::sum} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: mean argument validation
run_test "mean missing args" {
    if {![catch {::opencv::core::mean} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: meanStdDev argument validation
run_test "meanStdDev missing args" {
    if {![catch {::opencv::core::meanStdDev} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: countNonZero argument validation
run_test "countNonZero missing args" {
    if {![catch {::opencv::core::countNonZero} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: convertTo argument validation
run_test "convertTo missing args" {
    if {![catch {::opencv::core::convertTo} result]} {
        error "Should fail with missing -src and -rtype arguments"
    }
}

;# Test: setTo argument validation
run_test "setTo missing args" {
    if {![catch {::opencv::core::setTo} result]} {
        error "Should fail with missing -src and -value arguments"
    }
}

;# Test: setIdentity argument validation
run_test "setIdentity missing args" {
    if {![catch {::opencv::core::setIdentity} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: reshape argument validation
run_test "reshape missing args" {
    if {![catch {::opencv::core::reshape} result]} {
        error "Should fail with missing -src and -newshape arguments"
    }
}

;# Test: roi argument validation
run_test "roi missing args" {
    if {![catch {::opencv::core::roi} result]} {
        error "Should fail with missing -src and -rect arguments"
    }
}

;# Test: compare argument validation
run_test "compare missing args" {
    if {![catch {::opencv::core::compare} result]} {
        error "Should fail with missing -src1, -src2, and -cmpop arguments"
    }
}

;# Test: inRange argument validation
run_test "inRange missing args" {
    if {![catch {::opencv::core::inRange} result]} {
        error "Should fail with missing -src, -lowerb, and -upperb arguments"
    }
}

;# Test: hconcat argument validation
run_test "hconcat missing args" {
    if {![catch {::opencv::core::hconcat} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: vconcat argument validation
run_test "vconcat missing args" {
    if {![catch {::opencv::core::vconcat} result]} {
        error "Should fail with missing -src1 and -src2 arguments"
    }
}

;# Test: matInfo argument validation
run_test "matInfo missing args" {
    if {![catch {::opencv::core::matInfo} result]} {
        error "Should fail with missing -mat argument"
    }
}

;# Test: matAt argument validation
run_test "matAt missing args" {
    if {![catch {::opencv::core::matAt} result]} {
        error "Should fail with missing -mat and -index arguments"
    }
}

;# Test: repeat argument validation
run_test "repeat missing args" {
    if {![catch {::opencv::core::repeat} result]} {
        error "Should fail with missing -src, -ny, and -nx arguments"
    }
}

;# Test: range argument validation
run_test "range missing args" {
    if {![catch {::opencv::core::range} result]} {
        error "Should fail with missing -start and -end arguments"
    }
}

;# Test: diag argument validation
run_test "diag missing args" {
    if {![catch {::opencv::core::diag} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: trace argument validation
run_test "trace missing args" {
    if {![catch {::opencv::core::trace} result]} {
        error "Should fail with missing -src argument"
    }
}

;# Test: matSet argument validation
run_test "matSet missing args" {
    if {![catch {::opencv::core::matSet} result]} {
        error "Should fail with missing -mat, -index, and -value arguments"
    }
}

puts "========================================="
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