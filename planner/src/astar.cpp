#include "plan/astar.hpp"

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <limits>
#include <queue>
#include <utility>

namespace plan {

namespace {
// Jarak Manhattan. Admissible dan konsisten untuk gerakan 4 arah biaya 1.
int heuristic(Cell a, Cell b) {
    return std::abs(a.row - b.row) + std::abs(a.col - b.col);
}
}  // namespace

std::optional<std::vector<Cell>> astar(const Grid& grid, Cell start, Cell goal) {
    if (!grid.is_free(start) || !grid.is_free(goal)) return std::nullopt;

    const int cols = grid.cols();
    const int n = grid.rows() * cols;
    const int inf = std::numeric_limits<int>::max();

    auto idx = [cols](Cell c) { return c.row * cols + c.col; };
    auto cell_of = [cols](int i) { return Cell{i / cols, i % cols}; };

    std::vector<int> g(n, inf);
    std::vector<int> parent(n, -1);

    // (f = g + h, indeks sel), yang terkecil diambil dulu
    using Item = std::pair<int, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> open;

    g[idx(start)] = 0;
    open.push({heuristic(start, goal), idx(start)});

    const Cell dirs[4] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    while (!open.empty()) {
        const int cur = open.top().second;
        open.pop();

        const Cell c = cell_of(cur);
        if (c == goal) {
            std::vector<Cell> path;
            for (int i = cur; i != -1; i = parent[i]) {
                path.push_back(cell_of(i));
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const Cell& d : dirs) {
            const Cell nb{c.row + d.row, c.col + d.col};
            if (!grid.is_free(nb)) continue;

            const int ni = idx(nb);
            const int ng = g[cur] + 1;
            if (ng < g[ni]) {
                g[ni] = ng;
                parent[ni] = cur;
                open.push({ng + heuristic(nb, goal), ni});
            }
        }
    }

    return std::nullopt;
}

}  // namespace plan