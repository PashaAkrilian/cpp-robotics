#include <gtest/gtest.h>

#include <cmath>
#include <vector>

#include "plan/rrt.hpp"

using plan::Cell;
using plan::Grid;
using plan::Point;

namespace {

// Setiap titik jalur harus jatuh di sel yang bebas.
bool path_is_free(const Grid& g, const std::vector<Point>& path) {
    for (const Point& p : path) {
        const Cell c{static_cast<int>(std::lround(p.row)),
                     static_cast<int>(std::lround(p.col))};
        if (!g.is_free(c)) return false;
    }
    return true;
}

}  // namespace

TEST(RrtTest, FindsPathOnEmptyGrid) {
    Grid g(20, 20);
    auto path = plan::rrt(g, {0, 0}, {19, 19});
    ASSERT_TRUE(path.has_value());
    EXPECT_NEAR(path->front().row, 0.0, 1e-9);
    EXPECT_NEAR(path->front().col, 0.0, 1e-9);
    EXPECT_NEAR(path->back().row, 19.0, 1e-9);
    EXPECT_NEAR(path->back().col, 19.0, 1e-9);
    EXPECT_TRUE(path_is_free(g, *path));
}

TEST(RrtTest, FindsPathAroundWallWithGap) {
    Grid g(20, 20);
    for (int r = 0; r < 18; ++r) g.set_obstacle({r, 10});  // celah di baris 18..19

    plan::RrtParams prm;
    prm.max_iter = 20000;
    auto path = plan::rrt(g, {0, 0}, {0, 19}, prm);
    ASSERT_TRUE(path.has_value());
    EXPECT_TRUE(path_is_free(g, *path));
}

TEST(RrtTest, SameSeedGivesSamePath) {
    Grid g(20, 20);
    auto a = plan::rrt(g, {0, 0}, {19, 19});
    auto b = plan::rrt(g, {0, 0}, {19, 19});
    ASSERT_TRUE(a.has_value());
    ASSERT_TRUE(b.has_value());
    EXPECT_EQ(a->size(), b->size());
}

TEST(RrtTest, FailsWhenGoalIsWalledOff) {
    Grid g(20, 20);
    for (int r = 0; r < 20; ++r) g.set_obstacle({r, 10});

    plan::RrtParams prm;
    prm.max_iter = 500;
    EXPECT_FALSE(plan::rrt(g, {0, 0}, {0, 19}, prm).has_value());
}

TEST(RrtTest, BlockedStartReturnsNullopt) {
    Grid g(5, 5);
    g.set_obstacle({0, 0});
    EXPECT_FALSE(plan::rrt(g, {0, 0}, {4, 4}).has_value());
}