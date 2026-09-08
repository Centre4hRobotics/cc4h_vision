find_package(OpenCV REQUIRED)

include(FetchContent)

FetchContent_Declare(
    allwpilib
    GIT_REPOSITORY https://github.com/wpilibsuite/allwpilib.git
    GIT_TAG v2027.0.0-alpha-7
)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
    FIND_PACKAGE_ARGS
)
FetchContent_Declare(
    apriltag
    GIT_REPOSITORY https://github.com/AprilRobotics/apriltag
    GIT_TAG v3.4.5
    FIND_PACKAGE_ARGS 3 # Require v3 or greater
)
FetchContent_Declare(
    Eigen3
    GIT_REPOSITORY https://gitlab.com/libeigen/eigen.git
    GIT_TAG 5.0.1
    FIND_PACKAGE_ARGS
)

# Set options

## wpilib

set(BUILD_SHARED_LIBS OFF)
set(WPILIB_WITH_WPIMATH OFF)
set(WPILIB_WITH_WPILIB OFF)
set(WPILIB_WITH_SIMULATION_MODULES OFF)
set(WPILIB_NO_WERROR ON)

## nlohmann_json
set(JSON_MultipleHeaders OFF)
set(JSON_SystemInclude ON)

## Catch2
set(CATCH_INSTALL_DOCS OFF)
set(CATCH_INSTALL_EXTRAS OFF)

FetchContent_MakeAvailable(allwpilib nlohmann_json apriltag Eigen3)

if (CC4H_BUILD_TESTS)

    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.16.0
        FIND_PACKAGE_ARGS 3 # Require v3 or greater
    )

    FetchContent_MakeAvailable(Catch2)

endif()
