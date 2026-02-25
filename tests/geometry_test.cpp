#include "geometry.hpp"
#include <format>
#include <gtest/gtest.h>
#include <iterator>
#include <sstream>

using namespace geometry;

class GeometryCreationTest : public ::testing::Test {
protected:
    static void ExpectPointEq(const Point2D &expected, const Point2D &actual, double eps = 1e-9) {
        EXPECT_NEAR(expected.x, actual.x, eps);
        EXPECT_NEAR(expected.y, actual.y, eps);
    }
};


TEST_F(GeometryCreationTest, Line_CreationAndProperties) {
    Line line(Point2D(0, 0), Point2D(3, 4));

    EXPECT_NEAR(5.0, line.Length(), 1e-9);
    ExpectPointEq(Point2D(0.6, 0.8), line.Direction());

    auto bbox = line.BoundBox();
    EXPECT_DOUBLE_EQ(0.0, bbox.min_x);
    EXPECT_DOUBLE_EQ(0.0, bbox.min_y);
    EXPECT_DOUBLE_EQ(3.0, bbox.max_x);
    EXPECT_DOUBLE_EQ(4.0, bbox.max_y);

    ExpectPointEq(Point2D(1.5, 2.0), line.Center());
}

TEST_F(GeometryCreationTest, Triangle_CreationAndProperties) {
    Triangle tri(Point2D(0, 0), Point2D(4, 0), Point2D(2, 3));

    EXPECT_NEAR(6.0, tri.Area(), 1e-9);

    auto bbox = tri.BoundBox();
    EXPECT_DOUBLE_EQ(0.0, bbox.min_x);
    EXPECT_DOUBLE_EQ(0.0, bbox.min_y);
    EXPECT_DOUBLE_EQ(4.0, bbox.max_x);
    EXPECT_DOUBLE_EQ(3.0, bbox.max_y);

    ExpectPointEq(Point2D(2.0, 1.0), tri.Center());
}

TEST_F(GeometryCreationTest, Rectangle_CreationAndProperties) {
    Rectangle rect(Point2D(1, 2), 4.0, 3.0);

    ExpectPointEq(Point2D(5, 5), rect.TopRight());

    auto bbox = rect.BoundBox();
    EXPECT_DOUBLE_EQ(1.0, bbox.min_x);
    EXPECT_DOUBLE_EQ(2.0, bbox.min_y);
    EXPECT_DOUBLE_EQ(5.0, bbox.max_x);
    EXPECT_DOUBLE_EQ(5.0, bbox.max_y);

    ExpectPointEq(Point2D(3.0, 3.5), rect.Center());
}

TEST_F(GeometryCreationTest, RegularPolygon_CreationAndProperties) {
    RegularPolygon pentagon(Point2D(0, 0), 1.0, 5);

    auto vertices = pentagon.Vertices();
    EXPECT_EQ(5u, vertices.size());

    for (const auto &p : vertices) {
        EXPECT_NEAR(1.0, p.Length(), 1e-9);
    }

    auto bbox = pentagon.BoundBox();
    EXPECT_NEAR(2.0, bbox.max_x - bbox.min_x, 1e-9);
}

TEST_F(GeometryCreationTest, Circle_CreationAndProperties) {
    Circle circle(Point2D(2, 3), 5.0);

    auto bbox = circle.BoundBox();
    EXPECT_DOUBLE_EQ(-3.0, bbox.min_x);
    EXPECT_DOUBLE_EQ(-2.0, bbox.min_y);
    EXPECT_DOUBLE_EQ(7.0, bbox.max_x);
    EXPECT_DOUBLE_EQ(8.0, bbox.max_y);

    ExpectPointEq(Point2D(2, 3), circle.Center());

    auto vertices = circle.Vertices(8);
    EXPECT_EQ(8u, vertices.size());
}

TEST_F(GeometryCreationTest, Polygon_CreationAndProperties) {
    std::vector<Point2D> points = {{0, 0}, {4, 0}, {4, 3}, {2, 5}, {0, 3}};
    Polygon poly(points);

    auto bbox = poly.BoundBox();
    EXPECT_DOUBLE_EQ(0.0, bbox.min_x);
    EXPECT_DOUBLE_EQ(0.0, bbox.min_y);
    EXPECT_DOUBLE_EQ(4.0, bbox.max_x);
    EXPECT_DOUBLE_EQ(5.0, bbox.max_y);

    ExpectPointEq(Point2D(2.0, 2.5), poly.Center());
}

TEST_F(GeometryCreationTest, BoundingBox_Overlaps) {
    BoundingBox box1(0, 0, 4, 4);
    BoundingBox box2(3, 3, 7, 7);
    BoundingBox box3(5, 5, 10, 10);

    EXPECT_TRUE(box1.Overlaps(box2));
    EXPECT_FALSE(box1.Overlaps(box3));

    EXPECT_DOUBLE_EQ(4.0, box1.Width());
    EXPECT_DOUBLE_EQ(4.0, box1.Height());
}

TEST_F(GeometryCreationTest, Lines2DDyn_Operations) {
    Lines2DDyn lines;
    lines.Reserve(4);
    lines.PushBack(1.0, 2.0);
    lines.PushBack(3.0, 4.0);

    EXPECT_EQ(2u, lines.x.size());
    EXPECT_DOUBLE_EQ(1.0, lines.x[0]);
    EXPECT_DOUBLE_EQ(2.0, lines.y[0]);
    ExpectPointEq(Point2D(1, 2), lines.Front());
}

TEST_F(GeometryCreationTest, Lines2D_Triangle) {
    Triangle tri(Point2D(0, 0), Point2D(1, 0), Point2D(0, 1));
    auto lines = tri.Lines();
    EXPECT_EQ(4u, lines.x.size());
}

TEST_F(GeometryCreationTest, Lines2D_Rectangle) {
    Rectangle rect(Point2D(0, 0), 2, 2);
    auto lines = rect.Lines();
    EXPECT_EQ(5u, lines.x.size());
}

TEST_F(GeometryCreationTest, Circle_Lines) {
    Circle circle(Point2D(0, 0), 1.0);
    auto lines = circle.Lines(8);
    EXPECT_EQ(9u, lines.x.size());
}

TEST_F(GeometryCreationTest, RegularPolygon_Lines) {
    RegularPolygon poly(Point2D(0, 0), 1.0, 4);
    auto lines = poly.Lines();
    EXPECT_EQ(5u, lines.x.size());
}

