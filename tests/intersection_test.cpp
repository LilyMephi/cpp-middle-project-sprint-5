#include "geometry.hpp"
#include "intersections.hpp"
#include <gtest/gtest.h>
#include <optional>
#include <stdexcept>

using namespace geometry;
using namespace geometry::intersections;

class IntersectionTest : public ::testing::Test {
protected:
    static void ExpectPointEq(const Point2D &expected, const Point2D &actual, double eps = 1e-6) {
        EXPECT_NEAR(expected.x, actual.x, eps);
        EXPECT_NEAR(expected.y, actual.y, eps);
    }
};

TEST_F(IntersectionTest, LineLine_Intersect) {
    Shape s1 = Line(Point2D(0, 0), Point2D(4, 4));
    Shape s2 = Line(Point2D(0, 4), Point2D(4, 0));

    auto result = GetIntersectPoint(s1, s2);
    ASSERT_TRUE(result.has_value());
    ExpectPointEq(Point2D(2, 2), result.value());
}

TEST_F(IntersectionTest, LineLine_NoIntersectParallel) {
    Shape s1 = Line(Point2D(0, 0), Point2D(4, 0));
    Shape s2 = Line(Point2D(0, 1), Point2D(4, 1));

    auto result = GetIntersectPoint(s1, s2);
    EXPECT_FALSE(result.has_value());
}

TEST_F(IntersectionTest, LineLine_NoIntersect) {
    Shape s1 = Line(Point2D(0, 0), Point2D(2, 2));
    Shape s2 = Line(Point2D(3, 0), Point2D(5, 2));

    auto result = GetIntersectPoint(s1, s2);
    EXPECT_FALSE(result.has_value());
}

TEST_F(IntersectionTest, LineLine_Coincident) {
    Shape s1 = Line(Point2D(0, 0), Point2D(4, 0));
    Shape s2 = Line(Point2D(1, 0), Point2D(3, 0));

    auto result = GetIntersectPoint(s1, s2);
    EXPECT_FALSE(result.has_value());
}

TEST_F(IntersectionTest, LineCircle_OneIntersect) {
    Shape s1 = Line(Point2D(0, 0), Point2D(4, 0));
    Shape s2 = Circle(Point2D(2, 1), 1.0);

    auto result = GetIntersectPoint(s1, s2);
    ASSERT_TRUE(result.has_value());
    ExpectPointEq(Point2D(2, 0), result.value());
}

TEST_F(IntersectionTest, LineCircle_Tangent) {
    Shape s1 = Line(Point2D(0, 0), Point2D(4, 0));
    Shape s2 = Circle(Point2D(2, 1), 1.0);

    auto result = GetIntersectPoint(s1, s2);
    ASSERT_TRUE(result.has_value());
    ExpectPointEq(Point2D(2, 0), result.value());
}

TEST_F(IntersectionTest, LineCircle_TwoPoints_First) {
    Shape s1 = Line(Point2D(-2, 0), Point2D(4, 0));
    Shape s2 = Circle(Point2D(1, 1), 2.0);

    auto result = GetIntersectPoint(s1, s2);
    ASSERT_TRUE(result.has_value());
    ExpectPointEq(Point2D(2.73, 0), result.value(), 0.01);
}

TEST_F(IntersectionTest, LineCircle_NoIntersect) {
    Shape s1 = Line(Point2D(0, 0), Point2D(4, 0));
    Shape s2 = Circle(Point2D(2, 3), 0.5);

    auto result = GetIntersectPoint(s1, s2);
    EXPECT_FALSE(result.has_value());
}

TEST_F(IntersectionTest, LineCircle_DegenerateLine) {
    Shape s1 = Line(Point2D(1, 1), Point2D(1, 1));
    Shape s2 = Circle(Point2D(1, 1), 0.0);

    auto result = GetIntersectPoint(s1, s2);
    ASSERT_TRUE(result.has_value());
    ExpectPointEq(Point2D(1, 1), result.value());
}

TEST_F(IntersectionTest, CircleCircle_Intersect) {
    Shape s1 = Circle(Point2D(0, 0), 2.0);
    Shape s2 = Circle(Point2D(2, 0), 2.0);

    auto result = GetIntersectPoint(s1, s2);
    ASSERT_TRUE(result.has_value());
    ExpectPointEq(Point2D(1, 1.73), result.value(), 0.01);
}

TEST_F(IntersectionTest, CircleCircle_TangentExternal) {
    Shape s1 = Circle(Point2D(0, 0), 1.0);
    Shape s2 = Circle(Point2D(2, 0), 1.0);

    auto result = GetIntersectPoint(s1, s2);
    ASSERT_TRUE(result.has_value());
    ExpectPointEq(Point2D(1, 0), result.value());
}

TEST_F(IntersectionTest, CircleCircle_NoIntersect) {
    Shape s1 = Circle(Point2D(0, 0), 1.0);
    Shape s2 = Circle(Point2D(3, 0), 1.0);

    auto result = GetIntersectPoint(s1, s2);
    EXPECT_FALSE(result.has_value());
}

TEST_F(IntersectionTest, CircleCircle_Coincident) {
    Shape s1 = Circle(Point2D(0, 0), 1.0);
    Shape s2 = Circle(Point2D(0, 0), 1.0);

    auto result = GetIntersectPoint(s1, s2);
    EXPECT_FALSE(result.has_value());
}

TEST_F(IntersectionTest, LineTriangle_Throws) {
    Shape s1 = Line(Point2D(0, 0), Point2D(1, 1));
    Shape s2 = Triangle(Point2D(0, 0), Point2D(2, 0), Point2D(1, 2));

    EXPECT_THROW(GetIntersectPoint(s1, s2), std::logic_error);
}

TEST_F(IntersectionTest, CircleRectangle_Throws) {
    Shape s1 = Circle(Point2D(0, 0), 1.0);
    Shape s2 = Rectangle(Point2D(0, 0), 2, 2);

    EXPECT_THROW(GetIntersectPoint(s1, s2), std::logic_error);
}

TEST_F(IntersectionTest, LinePolygon_Throws) {
    Shape s1 = Line(Point2D(0, 0), Point2D(3, 3));
    std::vector<Point2D> points = {{0, 0}, {2, 0}, {2, 2}, {0, 2}};
    Shape s2 = Polygon(points);

    EXPECT_THROW(GetIntersectPoint(s1, s2), std::logic_error);
}

TEST_F(IntersectionTest, TriangleLine_Throws) {
    Shape s1 = Triangle(Point2D(0, 0), Point2D(2, 0), Point2D(1, 2));
    Shape s2 = Line(Point2D(0, 0), Point2D(1, 1));

    EXPECT_THROW(GetIntersectPoint(s1, s2), std::logic_error);
}

TEST_F(IntersectionTest, RectangleCircle_Throws) {
    Shape s1 = Rectangle(Point2D(0, 0), 2, 2);
    Shape s2 = Circle(Point2D(1, 1), 1.0);

    EXPECT_THROW(GetIntersectPoint(s1, s2), std::logic_error);
}

TEST_F(IntersectionTest, LineCircle_Commutative) {
    Shape s1 = Line(Point2D(0, 0), Point2D(4, 0));
    Shape s2 = Circle(Point2D(2, 1), 1.0);

    auto result1 = GetIntersectPoint(s1, s2);
    auto result2 = GetIntersectPoint(s2, s1);

    ASSERT_TRUE(result1.has_value());
    ASSERT_TRUE(result2.has_value());
    ExpectPointEq(result1.value(), result2.value());
}

TEST_F(IntersectionTest, CircleLine_Commutative) {
    Shape s1 = Circle(Point2D(0, 0), 2.0);
    Shape s2 = Line(Point2D(0, 2), Point2D(4, 2));

    auto result1 = GetIntersectPoint(s1, s2);
    auto result2 = GetIntersectPoint(s2, s1);

    ASSERT_TRUE(result1.has_value());
    ASSERT_TRUE(result2.has_value());
    ExpectPointEq(result1.value(), result2.value());
}
