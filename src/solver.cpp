#include <thermomatter/solver.hpp>

#include <stdexcept>
#include <utility>

namespace thermomatter {

Solver::Solver(double alpha, double h, double dt)
    : r_(alpha * dt / (h * h)) {
    if (alpha <= 0.0 || h <= 0.0 || dt <= 0.0) {
        throw std::invalid_argument("alpha, h and dt must be positive");
    }
    if (r_ > 0.25) {
        throw std::invalid_argument("Unstable: alpha * dt / h^2 must be <= 0.25");
    }
}

void Solver::step(const Grid& current, Grid& next) const {
    if (current.nx() != next.nx() || current.ny() != next.ny()) {
        throw std::invalid_argument("Grid sizes do not match");
    }
    for (std::size_t j = 1; j + 1 < current.ny(); ++j) {
        for (std::size_t i = 1; i + 1 < current.nx(); ++i) {
            next(i, j) = current(i, j)
                + r_ * (current(i + 1, j) + current(i - 1, j)
                      + current(i, j + 1) + current(i, j - 1)
                      - 4.0 * current(i, j));
        }
    }
}

void Solver::run(Grid& grid, std::size_t steps) const {
    Grid next = grid;
    for (std::size_t n = 0; n < steps; ++n) {
        step(grid, next);
        std::swap(grid, next);
    }
}

}
