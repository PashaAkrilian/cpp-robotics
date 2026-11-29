#pragma once 
#include <optional>
#include <vector>
#include "plan/grid.hpp"

namespace plan {

// Mengembalikan jalur dari start ke goal (keduanya ikut), atau std::nullopt jika tidak ada kalur.
// Gerakan 4 arah dengan biaya 1 per langkah.
std::optional<std::vector<Cell>> astar(const Grid& grid, Cell start, Cell goal); 

} // namespace plan 