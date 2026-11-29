#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>

#include "ctl/pid.hpp"
#include "ctl/periodic_timer.hpp"

int main() {
    using clock = std::chrono::steady_clock;
    constexpr long period_us = 10000;  // 100 Hz
    constexpr int steps = 300;         // 3 detik

    ctl::Pid pid(2.0, 1.5, 0.05, -10.0, 10.0);
    ctl::PeriodicTimer timer{std::chrono::microseconds(period_us)};

    const double setpoint = 1.0;
    const double tau = 0.5;
    double x = 0.0;   // keluaran plant
    double t = 0.0;   // waktu simulasi (detik)

    auto prev = clock::now();
    double dt = period_us * 1e-6;
    double max_jitter_us = 0.0;
    std::uint64_t missed = 0;

    for (int i = 0; i < steps; ++i) {
        const std::uint64_t ticks = timer.wait();
        if (ticks == 0) break;  // dihentikan sinyal
        missed += ticks - 1;

        const auto now = clock::now();
        if (i > 0) {
            const double elapsed_us =
                std::chrono::duration<double, std::micro>(now - prev).count();
            max_jitter_us = std::max(max_jitter_us, std::fabs(elapsed_us - period_us));
            dt = elapsed_us * 1e-6;  // pakai waktu nyata
        }
        prev = now;
        t += dt;

        const double u = pid.update(setpoint - x, dt);
        x += (u - x) * dt / tau;

        if (i % 20 == 0) {
            std::printf("t=%5.2fs  setpoint=%.2f  x=%.4f  u=%+.3f\n", t, setpoint, x, u);
        }
    }

    std::printf("\nAkhir x = %.4f\n", x);
    std::printf("Jitter terbesar = %.1f us\n", max_jitter_us);
    std::printf("Tick terlewat   = %llu\n", static_cast<unsigned long long>(missed));
    return 0;
}