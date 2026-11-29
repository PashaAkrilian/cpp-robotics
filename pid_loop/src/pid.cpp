#include "ctl/pid.hpp"

#include <algorithm>
#include <stdexcept>

namespace ctl {

Pid::Pid(double kp, double ki, double kd, double out_min, double out_max)
    : kp_(kp), ki_(ki), kd_(kd), out_min_(out_min), out_max_(out_max) {}

double Pid::update(double error, double dt) {
    if (dt <= 0.0) throw std::invalid_argument("dt harus > 0");

    const double deriv = first_ ? 0.0 : (error - prev_error_) / dt;
    first_ = false;
    prev_error_ = error;

    // Anti-windup: integral tidak diperbarui jika output sudah jenuh 
    // dan error masih mendorong ke arah yang sama.
    const double u_unsat = kp_ * error + ki_ * (integral_ + error * dt) + kd_ * deriv;
    const bool saturating = (u_unsat > out_max_ && error > 0.0) ||
                            (u_unsat < out_min_ && error < 0.0);
    if (!saturating) integral_ += error * dt;

    const double u = kp_ * error + ki_ * integral_ + kd_ * deriv;
    return std::clamp(u, out_min_, out_max_);
}

void Pid::reset() {
    integral_ = 0.0;
    prev_error_ = 0.0;
    first_ = true;
}

} // namespace ctl 