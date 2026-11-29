#pragma once
#include <optional>
#include <vector>
#include "plan/grid.hpp"

namespace plan {

struct Point {
    double row;
    double col;
};

struct RrtParams {
    int max_iter = 5000;      // jumlah maksimum sampel
    double step = 1.0;        // panjang maksimum satu langkah tree (dalam sel)
    double goal_tol = 1.0;    // jarak ke goal yang dianggap sudah sampai
    double goal_bias = 0.05;  // peluang sampel langsung diambil dari goal
    unsigned seed = 42;       // seed agar hasilnya bisa diulang
};

// Mengembalikan jalur dari start ke goal, atau std::nullopt jika gagal dalam max_iter.
// Jalur berupa titik kontinu; titik pertama start dan titik terakhir goal.
std::optional<std::vector<Point>> rrt(const Grid& grid, Cell start, Cell goal,
                                      const RrtParams& params = RrtParams{});

}  // namespace plan