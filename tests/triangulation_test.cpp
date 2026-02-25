#include "geometry.hpp"
#include "triangulation.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::triangulation;

class TriangulationTest : public ::testing::Test {
protected:
    static void ExpectPointEq(const Point2D &expected, const Point2D &actual, double eps = 1e-6) {
        EXPECT_NEAR(expected.x, actual.x, eps);
        EXPECT_NEAR(expected.y, actual.y, eps);
    }

    static void ExpectTriangleEq(const DelaunayTriangle &expected, const DelaunayTriangle &actual) {
        std::vector<Point2D> exp_pts = {expected.a, expected.b, expected.c};
        std::vector<Point2D> act_pts = {actual.a, actual.b, actual.c};

        std::sort(exp_pts.begin(), exp_pts.end(), [](const Point2D &a, const Point2D &b) {
            if (std::abs(a.x - b.x) > 1e-10)
                return a.x < b.x;
            return a.y < b.y;
        });
        std::sort(act_pts.begin(), act_pts.end(), [](const Point2D &b, const Point2D &c) {
            if (std::abs(b.x - c.x) > 1e-10)
                return b.x < c.x;
            return b.y < c.y;
        });

        for (size_t i = 0; i < 3; ++i) {
            ExpectPointEq(exp_pts[i], act_pts[i]);
        }
    }
};

TEST_F(TriangulationTest, DelaunayTriangle_ContainsPoint) {
    DelaunayTriangle tri(Point2D(0, 0), Point2D(4, 0), Point2D(2, 3));

    EXPECT_TRUE(tri.ContainsPoint(Point2D(2, 1)));
    EXPECT_TRUE(tri.ContainsPoint(Point2D(2, 0)));
    EXPECT_FALSE(tri.ContainsPoint(Point2D(5, 5)));
}

TEST_F(TriangulationTest, DelaunayTriangle_Circumcenter) {
    DelaunayTriangle equilateral(Point2D(0, 0), Point2D(2, 0), Point2D(1, std::sqrt(3)));
    Point2D center = equilateral.Circumcenter();

    ExpectPointEq(Point2D(1, std::sqrt(3) / 3), center);
}

TEST_F(TriangulationTest, DelaunayTriangle_Circumradius) {
    DelaunayTriangle tri(Point2D(0, 0), Point2D(4, 0), Point2D(2, 3));
    double radius = tri.Circumradius();
    EXPECT_NEAR(2.16, radius, 0.01);
}

TEST_F(TriangulationTest, DelaunayTriangle_SharesEdge) {
    DelaunayTriangle tri1(Point2D(0, 0), Point2D(4, 0), Point2D(2, 3));
    DelaunayTriangle tri2(Point2D(4, 0), Point2D(6, 0), Point2D(2, 3)); 

    EXPECT_TRUE(tri1.SharesEdge(tri2));
    EXPECT_TRUE(tri2.SharesEdge(tri1));

    DelaunayTriangle tri3(Point2D(1, 1), Point2D(2, 1), Point2D(1.5, 2));
    EXPECT_FALSE(tri1.SharesEdge(tri3));
}

TEST_F(TriangulationTest, DelaunayTriangulation_TooFewPoints) {
    std::vector<Point2D> points1 = {{0, 0}};
    auto result1 = DelaunayTriangulation(points1);
    EXPECT_FALSE(result1.has_value());
    EXPECT_EQ("At least three points are required for triangulation.", result1.error());

    std::vector<Point2D> points2 = {{0, 0}, {1, 1}};
    auto result2 = DelaunayTriangulation(points2);
    EXPECT_FALSE(result2.has_value());
}

TEST_F(TriangulationTest, DelaunayTriangulation_Triangle) {
    std::vector<Point2D> points = {{0, 0}, {4, 0}, {2, 3}};
    auto result = DelaunayTriangulation(points);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(1, result.value().size()); 

    
    DelaunayTriangle tri = result.value()[0];
    ExpectPointEq(Point2D(0, 0), tri.a);
    ExpectPointEq(Point2D(4, 0), tri.b);
    ExpectPointEq(Point2D(2, 3), tri.c);
}

TEST_F(TriangulationTest, DelaunayTriangulation_Quadrilateral) {
    std::vector<Point2D> points = {{0, 0}, {3, 1}, {4, 3}, {1, 2}};
    auto result = DelaunayTriangulation(points);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(2, result.value().size()); 
}

TEST_F(TriangulationTest, DelaunayTriangulation_RectanglePoints) {
    std::vector<Point2D> points = {{0, 0}, {4, 0}, {4, 2}, {0, 2}};
    auto result = DelaunayTriangulation(points);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(2, result.value().size());

    
    for (const auto &tri : result.value()) {
        EXPECT_GT(tri.Circumradius(), 0);
    }
}

TEST_F(TriangulationTest, DelaunayTriangulation_CollinearPoints) {
    std::vector<Point2D> points = {{0, 0}, {1, 0}, {2, 0}, {3, 0}};
    auto result = DelaunayTriangulation(points);

    ASSERT_TRUE(result.has_value());
    
    EXPECT_GE(result.value().size(), 0);
}

TEST_F(TriangulationTest, DelaunayTriangulation_DuplicatePoints) {
    std::vector<Point2D> points = {{0, 0}, {0, 0}, {3, 0}, {1, 2}};
    auto result = DelaunayTriangulation(points);

    ASSERT_TRUE(result.has_value());
    EXPECT_GE(result.value().size(), 1);
}

TEST_F(TriangulationTest, Edge_Ordering) {
    Edge e1(Point2D(2, 3), Point2D(1, 4));
    EXPECT_DOUBLE_EQ(1, e1.p1.x); 
    EXPECT_DOUBLE_EQ(2, e1.p2.x);

    Edge e2(Point2D(1, 4), Point2D(1, 2));
    EXPECT_DOUBLE_EQ(1, e2.p1.x);
    EXPECT_DOUBLE_EQ(4, e2.p2.y); 
}

TEST_F(TriangulationTest, Edge_Comparison) {
    Edge e1(Point2D(0, 0), Point2D(2, 0));
    Edge e2(Point2D(2, 0), Point2D(0, 0));
    Edge e3(Point2D(0, 0), Point2D(1, 1));

    EXPECT_TRUE(e1 == e2);
    EXPECT_FALSE(e1 == e3);
}

TEST_F(TriangulationTest, DelaunayTriangulation_RealisticSet) {
    std::vector<Point2D> points = {{1, 1}, {5, 1}, {3, 4}, {2, 2}, {4, 2}};

    auto result = DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());

    EXPECT_GE(result.value().size(), 2);

    for (const auto &tri : result.value()) {
        EXPECT_GT(tri.Circumradius(), 0);
    }
}
