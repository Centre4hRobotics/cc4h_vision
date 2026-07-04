#ifndef COORDINATE_SYSTEM_HPP
#define COORDINATE_SYSTEM_HPP

#include <opencv2/core/hal/interface.h>

#include <opencv2/core/mat.hpp>
#include <opencv2/core/matx.hpp>
#include <opencv2/core/quaternion.hpp>

#include "Eigen/Core"
#include "Eigen/Geometry"

namespace cc4h_vision {

class CoordinateTransform;

class CoordinateSystem {
private:
    /**
     * The transformation from the given coordinate system to the North-West-Up
     * (NWU) coordinate system
     */
    const Eigen::Matrix3d basis;
    friend CoordinateTransform;

public:
    CoordinateSystem() noexcept : basis(Eigen::Matrix3d::Identity()) {}
    CoordinateSystem(double m00, double m01, double m02, double m10, double m11,
                     double m12, double m20, double m21, double m22) noexcept
        : basis(Eigen::Matrix3d{
              {m00, m01, m02}, {m10, m11, m12}, {m20, m21, m22}}) {}

    static const CoordinateSystem NWU;
    static const CoordinateSystem EDN;
};

}  // namespace cc4h_vision

#endif
