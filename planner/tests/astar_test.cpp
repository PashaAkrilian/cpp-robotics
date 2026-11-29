#include <gtest/gtest.h>
#include "plan/astar.hpp"

using plan::Cell;
using plan::Grid;

TEST(AStarTest, StraightPathOnEmptyGrid) {
    Grid g(5, 5);
    auto path = plan::astar(g, {0, 0}, {0, 4});
    ASSERT_TRUE(path.has_value());
    EXPECT_EQ(path->size(), 5u);
    EXPECT_EQ(path->front(), (Cell{0, 0}));
    EXPECT_EQ(path->back(), (Cell{0, 4}));
}

TEST(AStarTest, DetoursAroundWall) {
    // Dinding vertikal di kolom 2, baris 0..3. Hanya baris 4 yang terbuka.
    Grid g(5, 5);
    for (int r = 0; r < 4; ++r) g.set_obstacle({r, 2});

    auto path = plan::astar(g, {0, 0}, {0, 4});
    ASSERT_TRUE(path.has_value());
    // Jalur terpendek: turun 4, ke kanan 4, naik 4 = 13 sel termasuk ujung
    EXPECT_EQ(path->size(), 13u);
    for (const Cell& c : *path) {
        EXPECT_TRUE(g.is_free(c));
    }
}

TEST(AStarTest, NoPathWhenGoalIsWalledOff) {
    Grid g(5, 5);
    for (int r = 0; r < 5; ++r) g.set_obstacle({r, 2});
    EXPECT_FALSE(plan::astar(g, {0, 0}, {0, 4}).has_value());
}

TEST(AStarTest, BlockedStartOrGoalReturnsNullopt) {
    Grid g(3, 3);
    g.set_obstacle({0, 0});
    EXPECT_FALSE(plan::astar(g, {0, 0}, {2, 2}).has_value());
    EXPECT_FALSE(plan::astar(g, {2, 2}, {0, 0}).has_value());
}

TEST(AStarTest, StartEqualsGoal) {
    Grid g(3, 3);
    auto path = plan::astar(g, {1, 1}, {1, 1});
    ASSERT_TRUE(path.has_value());
    EXPECT_EQ(path->size(), 1u);
}