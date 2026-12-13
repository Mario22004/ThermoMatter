#pragma once

#include <cstddef>

#include <thermomatter/grid.hpp>

namespace thermomatter {

class Solver {
public:
    Solver(double alpha, double h, double dt);

    double r() const noexcept { return r_; }

    // Edge cells of next are left untouched (fixed temperature boundary).
    void step(const Grid& current, Grid& next) const;
    void run(Grid& grid, std::size_t steps) const;

private:
    double r_;
};

}
