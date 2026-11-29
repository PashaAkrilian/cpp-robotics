#pragma once
#include <Eigen/Dense>

namespace xf {

// Transformasi homogen 4x4 (rotasi + translasi)
class Transform {
public:
    Transform();  // identitas

    static Transform translation(const Eigen::Vector3d& t);
    static Transform rotation_z(double angle_rad);

    // Komposisi: (A * B).apply(p) == A.apply(B.apply(p))
    Transform operator*(const Transform& other) const;

    Eigen::Vector3d apply(const Eigen::Vector3d& p) const;

    // Invers umum (untuk matriks apa pun)
    Transform inverse() const;

    // Invers khusus transformasi kaku: R^T dan -R^T t
    Transform inverse_rigid() const;

    const Eigen::Matrix4d& matrix() const { return m_; }

private:
    explicit Transform(const Eigen::Matrix4d& m) : m_(m) {}

    Eigen::Matrix4d m_;
};

}  // namespace xf