#include <tuple>

#include "Eigen/Core"
#include "Eigen/Geometry"
#include "catch2/catch_approx.hpp"
#include "catch2/catch_test_macros.hpp"
#include "catch2/generators/catch_generators.hpp"
#include "cc4h_vision/math/coordinate_system.hpp"
#include "cc4h_vision/math/coordinate_transform.hpp"

TEST_CASE("Test Coordinate Conversion on Vectors", "[math]") {
    // clang-format off
    auto params = GENERATE(
        std::tuple{Eigen::Vector3d{0, 0, 0}, cc4h_vision::CoordinateSystem::EDN, cc4h_vision::CoordinateSystem::EDN, Eigen::Vector3d{0, 0, 0}},
        std::tuple{Eigen::Vector3d{0, 0, 0}, cc4h_vision::CoordinateSystem::NWU, cc4h_vision::CoordinateSystem::EDN, Eigen::Vector3d{0, 0, 0}},
        std::tuple{Eigen::Vector3d{1, 0, 0}, cc4h_vision::CoordinateSystem::EDN, cc4h_vision::CoordinateSystem::NWU, Eigen::Vector3d{0, -1, 0}},
        std::tuple{Eigen::Vector3d{1, 0, 0}, cc4h_vision::CoordinateSystem::NWU, cc4h_vision::CoordinateSystem::EDN, Eigen::Vector3d{0, 0, 1}}
    );
    // clang-format on

    auto [value, from, to, expected] = params;
    cc4h_vision::CoordinateTransform transform =
        cc4h_vision::CoordinateTransform::between(from, to);
    Eigen::Vector3d applied = transform.apply(value);

    INFO("OG Vector: " << value);
    INFO("Transformed Vector: " << applied);
    INFO("Expected Vector: " << expected);

    double d = applied.dot(expected);

    REQUIRE(d == Catch::Approx(expected.squaredNorm()));
}

TEST_CASE("Test Coordinate Conversion on Quaternions", "[math]") {
    // clang-format off
    auto params = GENERATE(
        std::tuple{Eigen::Quaterniond{1, 0, 0, 0}, cc4h_vision::CoordinateSystem::EDN, cc4h_vision::CoordinateSystem::NWU, Eigen::Quaterniond{1, 0, 0, 0}},
        std::tuple{Eigen::Quaterniond{1, 0, 0, 0}, cc4h_vision::CoordinateSystem::NWU, cc4h_vision::CoordinateSystem::EDN, Eigen::Quaterniond{1, 0, 0, 0}}
    );
    // clang-format on

    auto [value, from, to, expected] = params;
    cc4h_vision::CoordinateTransform transform =
        cc4h_vision::CoordinateTransform::between(from, to);
    Eigen::Quaterniond applied = transform.apply(value);

    INFO("OG Quaternion: " << value);
    INFO("Transformed Quaternion: " << applied);
    INFO("Expected Quaternion: " << expected);

    double d = applied.dot(expected);

    REQUIRE(d == Catch::Approx(expected.squaredNorm()));
}
