#include "convex_hull.hpp"
#include <gtest/gtest.h>

using namespace geometry;
class GrahamScanTest : public ::testing::Test {
protected:
    static std::span<Point2D> makeSpan(std::vector<Point2D> &vec) { return vec; }
};

TEST_F(GrahamScanTest, LessThanThreePoints) {
    std::vector<Point2D> points1 = {{0, 0}};
    auto result1 = convex_hull::GrahamScan(makeSpan(points1));
    EXPECT_FALSE(result1.has_value());
    EXPECT_EQ(result1.error(), "At least three points are required for convex hull.");

    std::vector<Point2D> points2 = {{0, 0}, {1, 1}};
    auto result2 = convex_hull::GrahamScan(makeSpan(points2));
    EXPECT_FALSE(result2.has_value());
    EXPECT_EQ(result2.error(), "At least three points are required for convex hull.");
}

TEST_F(GrahamScanTest, RectanglePoints) {
    std::vector<Point2D> points = {{0, 0}, {2, 0}, {2, 1}, {0, 1}};
    auto result = convex_hull::GrahamScan(makeSpan(points));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().size(), 4);
    EXPECT_DOUBLE_EQ(result.value()[0].x, 0);
    EXPECT_DOUBLE_EQ(result.value()[0].y, 0);
    EXPECT_DOUBLE_EQ(result.value()[1].x, 2);
    EXPECT_DOUBLE_EQ(result.value()[1].y, 0);
}

TEST_F(GrahamScanTest, PointsWithOneInside) {
    std::vector<Point2D> points = {{0, 0}, {4, 0}, {4, 4}, {0, 4}, {2, 2}};
    auto result = convex_hull::GrahamScan(makeSpan(points));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().size(), 4);
}

TEST_F(GrahamScanTest, TrianglePoints) {
    std::vector<Point2D> points = {{0, 0}, {3, 1}, {1, 4}};
    auto result = convex_hull::GrahamScan(makeSpan(points));
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value().size(), 3);
}
