#include "geometry.hpp"
#include "queries.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::queries;

class QueriesTest : public ::testing::Test {
protected:
    static void ExpectPointEq(const Point2D &expected, const Point2D &actual, double eps = 0.01) {
        EXPECT_NEAR(expected.x, actual.x, eps);
        EXPECT_NEAR(expected.y, actual.y, eps);
    }

    static void ExpectDoubleEq(double expected, double actual, double eps = 0.01) {
        EXPECT_NEAR(expected, actual, eps);
    }
};

TEST_F(QueriesTest, DistanceToPoint_Line_Projection) {
    Shape line_shape = Line(Point2D(0, 0), Point2D(4, 0));
    Point2D test_point(2, 1);

    double distance = DistanceToPoint(line_shape, test_point);
    ExpectDoubleEq(1.0, distance);
}

TEST_F(QueriesTest, DistanceToPoint_Line_Endpoint) {
    Shape line_shape = Line(Point2D(0, 0), Point2D(2, 0));
    Point2D test_point(-1, 1);

    double distance = DistanceToPoint(line_shape, test_point);
    ExpectDoubleEq(std::sqrt(2.0), distance);
}

TEST_F(QueriesTest, DistanceToPoint_Line_Degenerate) {
    Shape line_shape = Line(Point2D(1, 1), Point2D(1, 1));
    Point2D test_point(1, 1);

    double distance = DistanceToPoint(line_shape, test_point);
    ExpectDoubleEq(0.0, distance);
}

TEST_F(QueriesTest, DistanceToPoint_Circle_Outside) {
    Shape circle_shape = Circle(Point2D(0, 0), 1.0);
    Point2D test_point(3, 4);

    double distance = DistanceToPoint(circle_shape, test_point);
    ExpectDoubleEq(std::sqrt(25.0) - 1.0, distance);
}

TEST_F(QueriesTest, DistanceToPoint_Circle_Inside) {
    Shape circle_shape = Circle(Point2D(0, 0), 2.0);
    Point2D test_point(0, 1);

    double distance = DistanceToPoint(circle_shape, test_point);
    ExpectDoubleEq(0.0, distance);
}

TEST_F(QueriesTest, DistanceToPoint_Rectangle_Edge) {
    Shape rect_shape = Rectangle(Point2D(0, 0), 4, 2);
    Point2D test_point(2, 3);

    double distance = DistanceToPoint(rect_shape, test_point);
    ExpectDoubleEq(1.0, distance);
}

TEST_F(QueriesTest, DistanceToPoint_Rectangle_Corner) {
    Shape rect_shape = Rectangle(Point2D(0, 0), 2, 2);
    Point2D test_point(-1, 3);

    double distance = DistanceToPoint(rect_shape, test_point);
    ExpectDoubleEq(1.41, distance);
}

TEST_F(QueriesTest, DistanceToPoint_Triangle) {
    Shape tri_shape = Triangle(Point2D(0, 0), Point2D(4, 0), Point2D(2, 3));
    Point2D test_point(2, 5);

    double distance = DistanceToPoint(tri_shape, test_point);
    ExpectDoubleEq(2.0, distance);
}

TEST_F(QueriesTest, DistanceToPoint_Polygon_VertexDistance) {
    std::vector<Point2D> points = {{0, 0}, {3, 0}, {3, 2}, {0, 2}};
    Shape poly_shape = Polygon(points);
    Point2D test_point(1, 4);

    double distance = DistanceToPoint(poly_shape, test_point);
    ExpectDoubleEq(2.23, distance);
}

TEST_F(QueriesTest, GetBoundBox_AllShapes) {
    Shape shapes[] = {Line(Point2D(1, 2), Point2D(4, 6)), Triangle(Point2D(0, 0), Point2D(3, 0), Point2D(1, 4)),
                      Rectangle(Point2D(1, 1), 3, 2),     RegularPolygon(Point2D(5, 5), 2, 5),
                      Circle(Point2D(3, 3), 2),           Polygon({{0, 1}, {4, 1}, {4, 5}})};

    BoundingBox expected[] = {{1, 2, 4, 6}, {0, 0, 3, 4}, {1, 1, 4, 3}, {3, 3, 7, 7}, {1, 1, 5, 5}, {0, 1, 4, 5}};

    for (size_t i = 0; i < 6; ++i) {
        auto bbox = GetBoundBox(shapes[i]);
        ExpectPointEq(expected[i].Center(), bbox.Center());
        EXPECT_NEAR(expected[i].Width(), bbox.Width(), 1e-9);
        EXPECT_NEAR(expected[i].Height(), bbox.Height(), 1e-9);
    }
}

TEST_F(QueriesTest, GetHeight_AllShapes) {
    Shape shapes[] = {Line(Point2D(0, 0), Point2D(3, 5)), Triangle(Point2D(0, 0), Point2D(4, 0), Point2D(2, 3)),
                      Rectangle(Point2D(1, 2), 4, 3), RegularPolygon(Point2D(0, 0), 1, 4), Circle(Point2D(2, 3), 2)};

    double expected_heights[] = {5.0, 3.0, 5.0, 1.0, 5.0};

    for (size_t i = 0; i < 5; ++i) {
        double height = GetHeight(shapes[i]);
        ExpectDoubleEq(expected_heights[i], height);
    }
}

TEST_F(QueriesTest, BoundingBoxesOverlap_True) {
    Shape rect1 = Rectangle(Point2D(0, 0), 4, 4);
    Shape rect2 = Rectangle(Point2D(2, 2), 4, 4);

    EXPECT_TRUE(BoundingBoxesOverlap(rect1, rect2));
}

TEST_F(QueriesTest, BoundingBoxesOverlap_False) {
    Shape rect1 = Rectangle(Point2D(0, 0), 2, 2);
    Shape rect2 = Rectangle(Point2D(3, 3), 2, 2);

    EXPECT_FALSE(BoundingBoxesOverlap(rect1, rect2));
}

TEST_F(QueriesTest, BoundingBoxesOverlap_Touching) {
    Shape rect1 = Rectangle(Point2D(0, 0), 3, 3);
    Shape rect2 = Rectangle(Point2D(3, 1), 2, 2);

    EXPECT_TRUE(BoundingBoxesOverlap(rect1, rect2));
}

TEST_F(QueriesTest, PointsExtractor_Line) {
    std::vector<Point2D> points;
    Shape line_shape = Line(Point2D(1, 2), Point2D(3, 4));

    std::visit(PointsExtractor{points}, line_shape);
    ASSERT_EQ(2, points.size());
    ExpectPointEq(Point2D(1, 2), points[0]);
    ExpectPointEq(Point2D(3, 4), points[1]);
}

TEST_F(QueriesTest, PointsExtractor_Triangle) {
    std::vector<Point2D> points;
    Shape tri_shape = Triangle(Point2D(0, 0), Point2D(2, 0), Point2D(1, 2));

    std::visit(PointsExtractor{points}, tri_shape);
    ASSERT_EQ(3, points.size());
    ExpectPointEq(Point2D(0, 0), points[0]);
    ExpectPointEq(Point2D(2, 0), points[1]);
    ExpectPointEq(Point2D(1, 2), points[2]);
}

TEST_F(QueriesTest, PointsExtractor_Rectangle) {
    std::vector<Point2D> points;
    Shape rect_shape = Rectangle(Point2D(0, 0), 2, 1);

    std::visit(PointsExtractor{points}, rect_shape);
    ASSERT_EQ(4, points.size());
    EXPECT_DOUBLE_EQ(0, points[0].x);
    EXPECT_DOUBLE_EQ(0, points[0].y);
    EXPECT_DOUBLE_EQ(2, points[1].x);
    EXPECT_DOUBLE_EQ(1, points[3].y);
}

TEST_F(QueriesTest, PointsExtractor_Circle) {
    std::vector<Point2D> points;
    Shape circle_shape = Circle(Point2D(0, 0), 1);

    std::visit(PointsExtractor{points}, circle_shape);
    EXPECT_EQ(30u, points.size());
}

