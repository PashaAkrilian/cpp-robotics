#include <gtest/gtest.h>
#include <Eigen/Dense>
#include "xf/transform.hpp"

namespace {
constexpr double kPi = 3.14159265358979323846;
}  // namespace

TEST(TransformTest, IdentityKeepsPoint) {
    Eigen::Vector3d p(1, 2, 3);
    EXPECT_TRUE(xf::Transform().apply(p).isApprox(p));
}

TEST(TransformTest, TranslationAddsOffset) {
    auto T = xf::Transform::translation(Eigen::Vector3d(10, 0, 0));
    EXPECT_TRUE(T.apply(Eigen::Vector3d(1, 2, 3)).isApprox(Eigen::Vector3d(11, 2, 3)));
}

TEST(TransformTest, RotationZBy90Degrees) {
    auto R = xf::Transform::rotation_z(kPi / 2);
    EXPECT_TRUE(R.apply(Eigen::Vector3d(1, 0, 0)).isApprox(Eigen::Vector3d(0, 1, 0), 1e-9));
}

TEST(TransformTest, CompositionAppliesRightmostFirst) {
    // Rotasi dulu (1,0,0) -> (0,1,0), lalu translasi +1 di X -> (1,1,0)
    auto T = xf::Transform::translation(Eigen::Vector3d(1, 0, 0));
    auto R = xf::Transform::rotation_z(kPi / 2);
    EXPECT_TRUE((T * R).apply(Eigen::Vector3d(1, 0, 0))
                    .isApprox(Eigen::Vector3d(1, 1, 0), 1e-9));
}

TEST(TransformTest, InverseUndoesTransform) {
    auto T = xf::Transform::translation(Eigen::Vector3d(2, -1, 5)) *
             xf::Transform::rotation_z(0.7);
    Eigen::Vector3d p(3, 4, 5);
    EXPECT_TRUE(T.inverse().apply(T.apply(p)).isApprox(p, 1e-9));
}

TEST(TransformTest, RigidInverseMatchesGeneralInverse) {
    auto T = xf::Transform::translation(Eigen::Vector3d(2, -1, 5)) *
             xf::Transform::rotation_z(0.7);
    EXPECT_TRUE(T.inverse_rigid().matrix().isApprox(T.inverse().matrix(), 1e-9));
}

TEST(TransformTest, RigidInverseUndoesTransform) {
    auto T = xf::Transform::translation(Eigen::Vector3d(2, -1, 5)) *
             xf::Transform::rotation_z(1.2);
    Eigen::Vector3d p(-3, 0.5, 7);
    EXPECT_TRUE(T.inverse_rigid().apply(T.apply(p)).isApprox(p, 1e-9));
}