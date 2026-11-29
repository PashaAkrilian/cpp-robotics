#include <gtest/gtest.h>

#include <stdexcept>

#include "ctl/pid.hpp"

TEST(PidTest, ProportionalOnly) {
    ctl::Pid pid(2.0, 0.0, 0.0, -100.0, 100.0);
    EXPECT_NEAR(pid.update(3.0, 0.1), 6.0, 1e-9);
}

TEST(PidTest, OutputIsClamped) {
    ctl::Pid pid(10.0, 0.0, 0.0, -1.0, 1.0);
    EXPECT_NEAR(pid.update(5.0, 0.1), 1.0, 1e-9);
    EXPECT_NEAR(pid.update(-5.0, 0.1), -1.0, 1e-9);
}

TEST(PidTest, AntiWindupLimitsIntegral) {
    // Integral berhenti naik saat output jenuh, jadi error berbalik
    // langsung menurunkan output (tidak perlu menunggu integral "turun" dulu).
    ctl::Pid pid(0.0, 1.0, 0.0, -1.0, 1.0);
    for (int i = 0; i < 50; ++i) pid.update(1.0, 0.1);
    EXPECT_NEAR(pid.update(-1.0, 0.1), 0.9, 1e-9);
}

TEST(PidTest, ResetClearsState) {
    ctl::Pid pid(0.0, 1.0, 0.0, -10.0, 10.0);
    pid.update(1.0, 0.1);
    pid.update(1.0, 0.1);
    pid.reset();
    EXPECT_NEAR(pid.update(1.0, 0.1), 0.1, 1e-9);
}

TEST(PidTest, NonPositiveDtThrows) {
    ctl::Pid pid(1.0, 0.0, 0.0, -1.0, 1.0);
    EXPECT_THROW(pid.update(1.0, 0.0), std::invalid_argument);
}