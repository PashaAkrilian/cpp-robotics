#pragma once 

namespace ctl {

class Pid {
public:
    Pid(double kp, double ki, double kd, double out_main, double out_max);

    //error = setpoint - measured, dt dalam detik (harus > 0)
    double update(double error, double dt);

    void reset();

private:
    double kp_;
    double ki_;
    double kd_;
    double out_min_;
    double out_max_;
    double integral_ = 0.0;
    double prev_error_ = 0.0;
    bool first_ = true;
};

} // namespace ctl 