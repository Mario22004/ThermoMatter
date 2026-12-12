#include <gtest/gtest.h>
#include <cstddef>
#include <stdexcept>
#include <thermomatter/grid.hpp>

using thermomatter::Grid;

TEST(GridTest, ConstructorSetsDimensions) {
    Grid g(4, 3);
    EXPECT_EQ(g.nx(), 4u);
    EXPECT_EQ(g.ny(), 3u);
    EXPECT_EQ(g.size(), 12u);
}

TEST(GridTest, AllCellsStartWithInitialValue) {
    Grid g(5, 4, 20.0);
    for (std::size_t j = 0; j < g.ny(); ++j) {
        for (std::size_t i = 0; i < g.nx(); ++i) {
            EXPECT_DOUBLE_EQ(g(i, j), 20.0);
        }
    }
}

TEST(GridTest, WriteThenReadReturnsSameValue) {
    Grid g(4, 3);
    g(2, 1) = 7.0;
    EXPECT_DOUBLE_EQ(g(2, 1), 7.0);
}

TEST(GridTest, TransposedCellsAreDifferent) {
    Grid g(4, 3);
    g(1, 2) = 5.0;
    EXPECT_DOUBLE_EQ(g(1, 2), 5.0);
    EXPECT_DOUBLE_EQ(g(2, 1), 0.0);
}

TEST(GridTest, StorageIsRowMajor) {
    Grid g(4, 3);
    g(2, 1) = 9.0;
    EXPECT_DOUBLE_EQ(g.data()[1 * 4 + 2], 9.0);
}

TEST(GridTest, ZeroDimensionThrows) {
    EXPECT_THROW(Grid(0, 3), std::invalid_argument);
    EXPECT_THROW(Grid(3, 0), std::invalid_argument);
}
