cmake_minimum_required(VERSION 3.31)

project(cc4h_vision LANGUAGES CXX)

option(CC4H_BUILD_TESTS "Build cc4h_vision tests?" ON)
option(CC4H_BUILD_EXAMPLES "Build cc4h_vision apps?" ON)
option(CC4H_BUILD_TOOLS "Build cc4h_vision tools?" ON)

add_library(cc4h_vision STATIC)

target_include_directories(cc4h_vision PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_include_directories(cc4h_vision PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_sources(cc4h_vision PRIVATE
    src/exceptions.cpp

    src/apriltag/apriltag_detector.cpp
    src/apriltag/apriltag_filter.cpp
    src/apriltag/apriltag.cpp
    src/apriltag/field.cpp
    src/apriltag/multitag.cpp
    src/apriltag/select_tag.cpp

    src/camera/camera_calibration.cpp
    src/camera/camera.cpp
    src/camera/frame.cpp
    src/camera/init_cameras.cpp
    src/camera/capture.cpp

    src/captures/gstreamer_capture.cpp
    src/captures/opencv_capture.cpp
    src/captures/virtual_capture.cpp

    src/math/coordinate_system.cpp
    src/math/coordinate_transform.cpp
    src/math/timestamp.cpp

    src/network/nt_entry.cpp
    src/network/network_tables.cpp
    src/network/video_stream.cpp
)

# Get dependencies
include(cmake/dependencies.cmake)

target_link_libraries(cc4h_vision
    PRIVATE
        ntcore
        cscore
        cameraserver
        wpiutil
        wpinet
        apriltag
        opencv_core
    PUBLIC
        Eigen3::Eigen
        nlohmann_json::nlohmann_json
)

# Tools
if (CC4H_BUILD_TOOLS)

    add_executable(calibrate tools/calibrate.cpp)

    target_link_libraries(calibrate PRIVATE cc4h_vision opencv_core)

endif()

# Examples
if (CC4H_BUILD_EXAMPLES)

    add_executable(single examples/singlecam.cpp)
    add_executable(testing examples/multicam.cpp)

    target_link_libraries(single PRIVATE cc4h_vision)
    target_link_libraries(testing PRIVATE cc4h_vision)

endif()

# Tests
if (CC4H_BUILD_TESTS)

    include(CTest)
    enable_testing()

    add_executable(unit_tests
        tests/test_coordinates.cpp
        tests/test.cpp
        tests/test_multitag.cpp
        tests/test_single_tag.cpp
    )

    target_link_libraries(unit_tests PRIVATE Catch2::Catch2WithMain cc4h_vision)
    include(Catch)
    catch_discover_tests(unit_tests)

endif()
