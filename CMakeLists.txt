cmake_minimum_required(VERSION 3.31)

project(cc4h_vision LANGUAGES CXX)

option(CC4H_BUILD_TESTS "Build cc4h_vision tests?" ON)
option(CC4H_BUILD_APPS "Build cc4h_vision apps?" ON)

add_library(cc4h_vision STATIC)

target_include_directories(cc4h_vision PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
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

    src/cameras/gstreamer_capture.cpp
    src/cameras/opencv_capture.cpp
    src/cameras/variants.cpp
    src/cameras/virtual_capture.cpp

    src/math/coordinate_system.cpp
    src/math/coordinate_transform.cpp

    src/network/nt_entry.cpp
    src/network/network_tables.cpp
    src/network/video_stream.cpp
)

# Get dependencies

find_package(OpenCV REQUIRED)

add_subdirectory(extern/allwpilib SYSTEM)
add_subdirectory(extern/json SYSTEM)
add_subdirectory(extern/apriltag SYSTEM)
add_subdirectory(extern/eigen SYSTEM)

target_link_libraries(cc4h_vision PUBLIC
    nlohmann_json
    ntcore
    cscore
    cameraserver
    wpiutil
    wpinet
    eigen
    apriltag
)
target_link_libraries(cc4h_vision PUBLIC ${OpenCV_LIBS})

# Examples
if (CC4H_BUILD_APPS)

    find_package(OpenCV REQUIRED COMPONENTS objdetect calib3d)

    add_executable(single app/single.cpp)
    add_executable(calibrate app/calibrate.cpp)
    add_executable(testing app/testing.cpp)

    target_link_libraries(single PRIVATE cc4h_vision)
    target_link_libraries(calibrate PRIVATE cc4h_vision ${OpenCV_LIBS})
    target_link_libraries(testing PRIVATE cc4h_vision)

endif()

# Tests
if (CC4H_BUILD_TESTS)

    include(CTest)
    enable_testing()

    add_subdirectory(extern/Catch2)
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
