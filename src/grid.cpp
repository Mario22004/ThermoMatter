#include <thermomatter/grid.hpp>

#include <stdexcept>

namespace thermomatter {

Grid::Grid(std::size_t nx, std::size_t ny, double initial_value)
    : nx_(nx), ny_(ny), data_(nx * ny, initial_value) {
    if (nx == 0 || ny == 0) {
        throw std::invalid_argument("Grid dimensions must be positive");
    }
}

}
