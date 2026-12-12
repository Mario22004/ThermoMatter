#pragma once

#include <cstddef>
#include <vector>

namespace thermomatter {

class Grid {
public:
    Grid(std::size_t nx, std::size_t ny, double initial_value = 0.0);

    std::size_t nx() const noexcept { return nx_; }
    std::size_t ny() const noexcept { return ny_; }
    std::size_t size() const noexcept { return data_.size(); }

    double& operator()(std::size_t i, std::size_t j) noexcept {
        return data_[j * nx_ + i];
    }
    const double& operator()(std::size_t i, std::size_t j) const noexcept {
        return data_[j * nx_ + i];
    }

    double* data() noexcept { return data_.data(); }
    const double* data() const noexcept { return data_.data(); }

private:
    std::size_t nx_;
    std::size_t ny_;
    std::vector<double> data_;
};

}
