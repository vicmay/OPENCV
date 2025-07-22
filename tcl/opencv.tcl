# TCL OpenCV Bindings - Main Interface
# Provides convenience procedures and constants for OpenCV operations

namespace eval opencv {
    # Color space conversion constants
    variable COLOR_BGR2GRAY 6
    variable COLOR_RGB2GRAY 7
    variable COLOR_BGR2HSV 40
    variable COLOR_HSV2BGR 54
    variable COLOR_BGR2RGB 4
    variable COLOR_RGB2BGR 4
    
    # Threshold types
    variable THRESH_BINARY 0
    variable THRESH_BINARY_INV 1
    variable THRESH_TRUNC 2
    variable THRESH_TOZERO 3
    variable THRESH_TOZERO_INV 4
    
    # Interpolation methods
    variable INTER_NEAREST 0
    variable INTER_LINEAR 1
    variable INTER_CUBIC 2
    variable INTER_AREA 3
    variable INTER_LANCZOS4 4
    
    # Flip codes
    variable FLIP_HORIZONTAL 1
    variable FLIP_VERTICAL 0
    variable FLIP_BOTH -1
    
    # Video codecs
    variable FOURCC_MJPG 1196444237
    variable FOURCC_MP4V 1983148141
    variable FOURCC_XVID 1145656920
    variable FOURCC_H264 875967048
    
    # Matrix types
    variable CV_8UC1 0
    variable CV_8UC2 8
    variable CV_8UC3 16
    variable CV_8UC4 24
    variable CV_8SC1 1
    variable CV_8SC2 9
    variable CV_8SC3 17
    variable CV_8SC4 25
    variable CV_16UC1 2
    variable CV_16UC2 10
    variable CV_16UC3 18
    variable CV_16UC4 26
    variable CV_16SC1 3
    variable CV_16SC2 11
    variable CV_16SC3 19
    variable CV_16SC4 27
    variable CV_32SC1 4
    variable CV_32SC2 12
    variable CV_32SC3 20
    variable CV_32SC4 28
    variable CV_32FC1 5
    variable CV_32FC2 13
    variable CV_32FC3 21
    variable CV_32FC4 29
    variable CV_64FC1 6
    variable CV_64FC2 14
    variable CV_64FC3 22
    variable CV_64FC4 30
}

# Convenience procedures (CamelCase only)

# Remove or fix procs that shadow C commands
# Remove the matCreate proc entirely, as it is not needed and causes recursion
# Remove the matSet proc if it exists and just calls itself
# (Repeat for any other procs that shadow C commands)

proc opencv::imRead {filename {flags ""}} {
    if {$flags eq ""} {
        return [opencv::imread $filename]
    } else {
        return [opencv::imread $filename $flags]
    }
}

proc opencv::imWrite {filename mat} {
    opencv::imwrite $filename $mat
}

proc opencv::imShow {windowName mat} {
    opencv::imshow $windowName $mat
}

proc opencv::waitKey {{delay 0}} {
    return [opencv::waitKey $delay]
}

proc opencv::gaussianBlur {src ksizeX ksizeY {sigmaX 0.0}} {
    return [opencv::gaussianBlur $src $ksizeX $ksizeY $sigmaX]
}

proc opencv::cvtColor {src code} {
    return [opencv::cvtColor $src $code]
}

proc opencv::threshold {src thresh maxval} {
    return [opencv::threshold $src $thresh $maxval]
}

proc opencv::canny {src threshold1 {threshold2 ""}} {
    if {$threshold2 eq ""} {
        return [opencv::canny $src $threshold1]
    } else {
        return [opencv::canny $src $threshold1 $threshold2]
    }
}

proc opencv::resize {src size {interpolation ""}} {
    if {$interpolation eq ""} {
        return [opencv::resize $src $size]
    } else {
        return [opencv::resize $src $size $interpolation]
    }
}

proc opencv::flip {src flipCode} {
    return [opencv::flip $src $flipCode]
}

proc opencv::videoCaptureCreate {source {name ""}} {
    if {$name eq ""} {
        return [opencv::videoCaptureCreate $source]
    } else {
        return [opencv::videoCaptureCreate $source $name]
    }
}

proc opencv::videoCaptureRead {capName} {
    return [opencv::videoCaptureRead $capName]
}

proc opencv::videoCaptureRelease {capName} {
    opencv::videoCaptureRelease $capName
}

proc opencv::videoWriterCreate {filename fourcc fps size {name ""}} {
    if {$name eq ""} {
        return [opencv::videoWriterCreate $filename $fourcc $fps $size]
    } else {
        return [opencv::videoWriterCreate $filename $fourcc $fps $size $name]
    }
}

proc opencv::videoWriterWrite {writerName frame} {
    opencv::videoWriterWrite $writerName $frame
}

proc opencv::videoWriterRelease {writerName} {
    opencv::videoWriterRelease $writerName
}

proc opencv::line {img pt1 pt2 color} {
    return [opencv::line $img $pt1 $pt2 $color]
}

proc opencv::rectangle {img pt1 pt2 {color ""}} {
    if {$color eq ""} {
        return [opencv::rectangle $img $pt1 $pt2]
    } else {
        return [opencv::rectangle $img $pt1 $pt2 $color]
    }
}

proc opencv::circle {img center radius {color ""}} {
    if {$color eq ""} {
        return [opencv::circle $img $center $radius]
    } else {
        return [opencv::circle $img $center $radius $color]
    }
}

proc opencv::putText {img text org {color ""}} {
    if {$color eq ""} {
        return [opencv::putText $img $text $org]
    } else {
        return [opencv::putText $img $text $org $color]
    }
}

proc opencv::goodFeaturesToTrack {img {maxCorners 25} {qualityLevel 0.01}} {
    return [opencv::goodFeaturesToTrack $img $maxCorners $qualityLevel]
}

proc opencv::cornerHarris {img {blockSize 2} {ksize 3}} {
    return [opencv::cornerHarris $img $blockSize $ksize]
}

# Export all procedures to global namespace
namespace export * 