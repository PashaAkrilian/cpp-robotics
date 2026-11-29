#include <gtest/gtest.h>
#include <Eigen/Dense>
#include "xf/frame_graph.hpp"

namespace {
constexpr double kPi = 3.14159265358979323846;
}  // namespace

TEST(FrameGraphTest, DirectLookup) {
    xf::FrameGraph g;
    g.add("world", "body", xf::Transform::translation(Eigen::Vector3d(1, 0, 0)));

    auto t = g.lookup("body", "world");
    ASSERT_TRUE(t.has_value());
    EXPECT_TRUE(t->apply(Eigen::Vector3d(0, 0, 0)).isApprox(Eigen::Vector3d(1, 0, 0)));
}

TEST(FrameGraphTest, ReverseLookup) {
    xf::FrameGraph g;
    g.add("world", "body", xf::Transform::translation(Eigen::Vector3d(1, 0, 0)));

    auto t = g.lookup("world", "body");
    ASSERT_TRUE(t.has_value());
    EXPECT_TRUE(t->apply(Eigen::Vector3d(1, 0, 0)).isApprox(Eigen::Vector3d(0, 0, 0), 1e-9));
}

TEST(FrameGraphTest, ChainLookupCameraToWorld) {
    // Kamera -> body (rotasi 90°) -> world (translasi +1 di X)
    xf::FrameGraph g;
    g.add("world", "body", xf::Transform::translation(Eigen::Vector3d(1, 0, 0)));
    g.add("body", "camera", xf::Transform::rotation_z(kPi / 2));

    auto t = g.lookup("camera", "world");
    ASSERT_TRUE(t.has_value());
    EXPECT_TRUE(t->apply(Eigen::Vector3d(1, 0, 0)).isApprox(Eigen::Vector3d(1, 1, 0), 1e-9));
}

TEST(FrameGraphTest, ChainLookupWorldToCameraIsInverse) {
    xf::FrameGraph g;
    g.add("world", "body", xf::Transform::translation(Eigen::Vector3d(1, 0, 0)));
    g.add("body", "camera", xf::Transform::rotation_z(kPi / 2));

    auto t = g.lookup("world", "camera");
    ASSERT_TRUE(t.has_value());
    EXPECT_TRUE(t->apply(Eigen::Vector3d(1, 1, 0)).isApprox(Eigen::Vector3d(1, 0, 0), 1e-9));
}

TEST(FrameGraphTest, UnconnectedFramesReturnNullopt) {
    xf::FrameGraph g;
    g.add("a", "b", xf::Transform());
    EXPECT_FALSE(g.lookup("a", "c").has_value());
}

TEST(FrameGraphTest, SameFrameIsIdentity) {
    xf::FrameGraph g;
    g.add("a", "b", xf::Transform::translation(Eigen::Vector3d(5, 5, 5)));

    auto t = g.lookup("a", "a");
    ASSERT_TRUE(t.has_value());
    EXPECT_TRUE(t->apply(Eigen::Vector3d(2, 3, 4)).isApprox(Eigen::Vector3d(2, 3, 4)));
}