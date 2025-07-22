# Test configuration for TCL OpenCV bindings

# Find TCL
find_package(TCL REQUIRED)

# Set executable permissions
file(CHMOD ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_tcl.tcl PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE)

# Add test
add_test(NAME test_opencv_tcl COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_tcl.tcl)
add_test(NAME test_opencv_saliency COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_saliency.tcl)
add_test(NAME test_opencv_bioinspired COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_bioinspired.tcl)
add_test(NAME test_opencv_dnn COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_dnn.tcl)
add_test(NAME test_opencv_core COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_core.tcl)
add_test(NAME test_opencv_imgproc COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_imgproc.tcl)
add_test(NAME test_opencv_ml COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_ml.tcl)
add_test(NAME test_opencv_aruco COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_aruco.tcl)
add_test(NAME test_opencv_xphoto COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_xphoto.tcl)
add_test(NAME test_opencv_optflow COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_optflow.tcl)
add_test(NAME test_opencv_tracking COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_tracking.tcl)
add_test(NAME test_opencv_drawing COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_drawing.tcl)
add_test(NAME test_opencv_bgsegm COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_bgsegm.tcl)
add_test(NAME test_opencv_text COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_text.tcl)
add_test(NAME test_opencv_highgui COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_highgui.tcl)
add_test(NAME test_opencv_imgcodecs COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_imgcodecs.tcl)
add_test(NAME test_opencv_plot COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_plot.tcl)
add_test(NAME test_opencv_face COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_face.tcl)
add_test(NAME test_opencv_feature_detection COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_feature_detection.tcl)
add_test(NAME test_opencv_flann COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_flann.tcl)
add_test(NAME test_opencv_photo COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_photo.tcl)
add_test(NAME test_opencv_stitching COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_stitching.tcl)
add_test(NAME test_opencv_surface_matching COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_surface_matching.tcl)
add_test(NAME test_opencv_objdetect COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_objdetect.tcl)
add_test(NAME test_opencv_structured_light COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_opencv_structured_light.tcl)

# Set test properties
set_tests_properties(test_opencv_tcl PROPERTIES
    ENVIRONMENT "TCLLIBPATH=${CMAKE_BINARY_DIR}"
) 
# Placeholder for future face module tests
# add_test(NAME test_face COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_face.tcl) 
# Placeholder for future text module tests
# add_test(NAME test_text COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_text.tcl) 
# Placeholder for future tracking module tests
# add_test(NAME test_tracking COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_tracking.tcl) 
# Placeholder for future aruco module tests
# add_test(NAME test_aruco COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_aruco.tcl) 
# Placeholder for future bgsegm module tests
# add_test(NAME test_bgsegm COMMAND tclsh ${CMAKE_CURRENT_SOURCE_DIR}/test_bgsegm.tcl) 