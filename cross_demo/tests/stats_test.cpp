#include <gtest/gtest.h>
#include <stdexcept>
#include <string>
#include "cross/stats.hpp"

TEST(StatsTest, MeanSimpleList) {
    EXPECT_DOUBLE_EQ(cross::mean({1.0, 2.0, 3.0, 4.0, 5.0}), 3.0);
}

TEST(StatsTest, VarianceOfSimpleList) {
    EXPECT_DOUBLE_EQ(cross::variance({1.0, 2.0, 3.0, 4.0, 5.0}), 2.0);
}

TEST(StatsTest, MeanOfEmptyThrows) {
    EXPECT_THROW(cross::mean({}), std::invalid_argument);
}

TEST(StatsTest, ArchIsKnown) {
    EXPECT_NE(std::string(cross::target_arch()), "unknown");
}