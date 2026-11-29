#include "xf/transform.hpp"

#include <cmath>

namespace xf {

Transform::Transform() : m_(Eigen::Matrix4d::Identity()) {}

Transform Transform::translation(const Eigen::Vector3d& t) {
    Eigen::Matrix4d m = Eigen::Matrix4d::Identity();
    m.block<3, 1>(0, 3) = t;
    return Transform(m);
}

Transform Transform::rotation_z(double angle_rad) {
    Eigen::Matrix4d m = Eigen::Matrix4d::Identity();
    const double c = std::cos(angle_rad);
    const double s = std::sin(angle_rad);
    m(0, 0) = c;  m(0, 1) = -s;
    m(1, 0) = s;  m(1, 1) = c;
    return Transform(m);
}

Transform Transform::operator*(const Transform& other) const {
    return Transform(m_ * other.m_);
}

Eigen::Vector3d Transform::apply(const Eigen::Vector3d& p) const {
    Eigen::Vector4d h(p.x(), p.y(), p.z(), 1.0);
    Eigen::Vector4d r = m_ * h;
    return r.head<3>();
}

Transform Transform::inverse() const {
    return Transform(m_.inverse());
}

Transform Transform::inverse_rigid() const {
    const Eigen::Matrix3d R = m_.block<3, 3>(0, 0);
    const Eigen::Vector3d t = m_.block<3, 1>(0, 3);

    Eigen::Matrix4d inv = Eigen::Matrix4d::Identity();
    inv.block<3, 3>(0, 0) = R.transpose();
    inv.block<3, 1>(0, 3) = -R.transpose() * t;
    return Transform(inv);
}

}  // namespace xf