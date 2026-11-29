#include <cmath>
#include <iostream>
#include <optional>
#include <set>
#include <utility>
#include <vector>

#include "plan/astar.hpp"
#include "plan/rrt.hpp"

namespace {

using Key = std::pair<int, int>;

// Panjang jalur RRT: jumlah jarak antar titik berurutan.
double path_length(const std::vector<plan::Point>& path) {
    double len = 0.0;
    for (std::size_t i = 1; i < path.size(); ++i) {
        len += std::hypot(path[i].row - path[i - 1].row, path[i].col - path[i - 1].col);
    }
    return len;
}

void draw(const plan::Grid& g, plan::Cell start, plan::Cell goal,
          const std::set<Key>& astar_cells, const std::set<Key>& rrt_cells) {
    for (int r = 0; r < g.rows(); ++r) {
        for (int c = 0; c < g.cols(); ++c) {
            const plan::Cell cell{r, c};
            const Key k{r, c};
            char ch = '.';
            if (!g.is_free(cell)) {
                ch = '#';
            } else if (astar_cells.count(k) && rrt_cells.count(k)) {
                ch = 'X';
            } else if (astar_cells.count(k)) {
                ch = '*';
            } else if (rrt_cells.count(k)) {
                ch = 'o';
            }
            if (cell == start) ch = 'S';
            if (cell == goal) ch = 'G';
            std::cout << ch;
        }
        std::cout << '\n';
    }
}

}  // namespace

int main() {
    plan::Grid g(10, 20);
    for (int r = 0; r < 7; ++r) g.set_obstacle({r, 8});
    for (int r = 3; r < 10; ++r) g.set_obstacle({r, 14});

    const plan::Cell start{0, 0};
    const plan::Cell goal{9, 19};

    // A*: jalur sel-demi-sel, pasti terpendek di grid 4 arah
    std::set<Key> astar_cells;
    auto a_path = plan::astar(g, start, goal);
    if (!a_path) {
        std::cout << "A*: jalur tidak ditemukan\n";
        return 1;
    }
    for (const auto& c : *a_path) astar_cells.insert({c.row, c.col});

    // RRT: jalur titik kontinu, dibulatkan ke sel untuk digambar
    std::set<Key> rrt_cells;
    plan::RrtParams prm;
    prm.seed = 7;
    auto r_path = plan::rrt(g, start, goal, prm);
    if (r_path) {
        for (const auto& p : *r_path) {
            rrt_cells.insert({static_cast<int>(std::lround(p.row)),
                              static_cast<int>(std::lround(p.col))});
        }
    }

    draw(g, start, goal, astar_cells, rrt_cells);

    std::cout << "\nLegenda: * = A*, o = RRT, X = keduanya, S = start, G = goal, # = penghalang\n";
    std::cout << "A*  : " << a_path->size() << " sel\n";
    if (r_path) {
        std::cout << "RRT : panjang " << path_length(*r_path) << " sel (" << r_path->size()
                  << " titik)\n";
    } else {
        std::cout << "RRT : jalur tidak ditemukan dengan seed ini\n";
    }
    return 0;
}