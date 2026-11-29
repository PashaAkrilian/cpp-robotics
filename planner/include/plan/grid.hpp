#pragma once
#include <vector>

namespace plan {

struct Cell {
    int row;
    int col;

    bool operator==(const Cell& o) const { return row == o.row && col == o.col; }
    bool operator!=(const Cell& o) const { return !(*this == o); }
};

class Grid {
public:
    Grid(int rows, int cols) : rows_(rows), cols_(cols), blocked_(rows * cols, false) {}

    int rows() const { return rows_; }
    int cols() const { return cols_; }

    bool in_bounds(Cell c) const {
        return c.row >= 0 && c.row < rows_ && c.col >= 0 && c.col < cols_;
    }

    bool is_free(Cell c) const {
        return in_bounds(c) && !blocked_[c.row * cols_ + c.col];
    }

    void set_obstacle(Cell c, bool blocked = true) {
        if (in_bounds(c)) blocked_[c.row * cols_ + c.col] = blocked;
    }

private:
    int rows_;
    int cols_;
    std::vector<bool> blocked_;
};

}  // namespace plan