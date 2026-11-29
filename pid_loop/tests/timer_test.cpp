#include <gtest/gtest.h>

#include <chrono>

#include "ctl/periodic_timer.hpp"

TEST(PeriodicTimerTest, TicksAtRoughlyTheRequestedRate) {
    using clock = std::chrono::steady_clock;
    ctl::PeriodicTimer timer(std::chrono::milliseconds(10));

    const auto start = clock::now();
    for (int i = 0; i < 10; ++i) {
        EXPECT_GE(timer.wait(), 1u);
    }
    const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - start);

    // 10 tick × 10 ms = 100 ms. Batas longgar supaya tidak rapuh di mesin yang sibuk.
    EXPECT_GE(elapsed.count(), 90);
    EXPECT_LE(elapsed.count(), 250);
}