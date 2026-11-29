#include "plan/rrt.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <random>

namespace plan {

namespace {

struct Node {
    Point p;
    int parent;  // indeks node induk, -1 untuk root
};

double dist(Point a, Point b) {
    return std::hypot(a.row - b.row, a.col - b.col);
}

// Cek tabrakan dengan memeriksa sel di sepanjang segmen, setiap 0.1 sel.
bool segment_free(const Grid& grid, Point a, Point b) {
    const double dr = b.row - a.row;
    const double dc = b.col - a.col;
    const int steps = std::max(1, static_cast<int>(std::ceil(dist(a, b) / 0.1)));

    for (int i = 0; i <= steps; ++i) {
        const double t = static_cast<double>(i) / steps;
        const Cell c{static_cast<int>(std::lround(a.row + t * dr)),
                     static_cast<int>(std::lround(a.col + t * dc))};
        if (!grid.is_free(c)) return false;
    }
    return true;
}

}  // namespace

std::optional<std::vector<Point>> rrt(const Grid& grid, Cell start, Cell goal,
                                      const RrtParams& prm) {
    if (!grid.is_free(start) || !grid.is_free(goal)) return std::nullopt;

    std::mt19937 rng(prm.seed);
    std::uniform_real_distribution<double> row_dist(0.0, grid.rows() - 1);
    std::uniform_real_distribution<double> col_dist(0.0, grid.cols() - 1);
    std::uniform_real_distribution<double> unit(0.0, 1.0);

    const Point goal_p{static_cast<double>(goal.row), static_cast<double>(goal.col)};
    std::vector<Node> tree{{{static_cast<double>(start.row), static_cast<double>(start.col)}, -1}};

    for (int it = 0; it < prm.max_iter; ++it) {
        const Point target = (unit(rng) < prm.goal_bias)
                                 ? goal_p
                                 : Point{row_dist(rng), col_dist(rng)};

        // Cari node terdekat di tree (brute force)
        int near = 0;
        double best = std::numeric_limits<double>::max();
        for (int i = 0; i < static_cast<int>(tree.size()); ++i) {
            const double d = dist(tree[i].p, target);
            if (d < best) {
                best = d;
                near = i;
            }
        }

        // Bergerak maksimal `step` dari node terdekat ke arah target
        const Point np = tree[near].p;
        Point new_p = target;
        if (best > prm.step) {
            const double k = prm.step / best;
            new_p = {np.row + (target.row - np.row) * k, np.col + (target.col - np.col) * k};
        }

        if (!segment_free(grid, np, new_p)) continue;

        tree.push_back({new_p, near});
        const int ni = static_cast<int>(tree.size()) - 1;

        // Sudah dekat goal dan jalurnya bebas? Susun jalur dari daun ke root.
        if (dist(new_p, goal_p) <= prm.goal_tol && segment_free(grid, new_p, goal_p)) {
            std::vector<Point> path;
            path.push_back(goal_p);
            for (int i = ni; i != -1; i = tree[i].parent) {
                path.push_back(tree[i].p);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }
    }

    return std::nullopt;
}

}  // namespace plan