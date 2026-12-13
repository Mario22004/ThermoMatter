#include <gtest/gtest.h>

#include <cstddef>
#include <stdexcept>

#include <thermomatter/grid.hpp>
#include <thermomatter/solver.hpp>

using thermomatter::Grid;
using thermomatter::Solver;

TEST(SolverTest, UniformPlateStaysUniform) {
    Grid g(10, 10, 50.0);
    Solver solver(1.0, 1.0, 0.2);
    solver.run(g, 100);
    for (std::size_t j = 0; j < g.ny(); ++j) {
        for (std::size_t i = 0; i < g.nx(); ++i) {
            EXPECT_NEAR(g(i, j), 50.0, 1e-9);
        }
    }
}

TEST(SolverTest, HotCellSpreadsToNeighbours) {
    Grid g(5, 5);
    g(2, 2) = 100.0;
    Solver solver(1.0, 1.0, 0.1);
    solver.run(g, 1);
    EXPECT_NEAR(g(2, 2), 60.0, 1e-9);
    EXPECT_NEAR(g(1, 2), 10.0, 1e-9);
    EXPECT_NEAR(g(3, 2), 10.0, 1e-9);
    EXPECT_NEAR(g(2, 1), 10.0, 1e-9);
    EXPECT_NEAR(g(2, 3), 10.0, 1e-9);
    EXPECT_NEAR(g(1, 1), 0.0, 1e-9);
}

TEST(SolverTest, EdgesKeepTheirTemperature) {
    Grid g(6, 6);
    for (std::size_t j = 0; j < g.ny(); ++j) {
        g(0, j) = 100.0;
    }
    Solver solver(1.0, 1.0, 0.2);
    solver.run(g, 50);
    for (std::size_t j = 0; j < g.ny(); ++j) {
        EXPECT_DOUBLE_EQ(g(0, j), 100.0);
        EXPECT_DOUBLE_EQ(g(5, j), 0.0);
    }
}

TEST(SolverTest, UnstableTimeStepThrows) {
    EXPECT_THROW(Solver(1.0, 1.0, 0.3), std::invalid_argument);
}
