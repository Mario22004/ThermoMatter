#include <gtest/gtest.h>

#include <thermomatter/grid.hpp>

using thermomatter::Grid;

TEST(GridTest, ConstructorSetsDimensions) {
    Grid g(4, 3);
    EXPECT_EQ(g.nx(), 4u);
    EXPECT_EQ(g.ny(), 3u);
    EXPECT_EQ(g.size(), 12u);
}
