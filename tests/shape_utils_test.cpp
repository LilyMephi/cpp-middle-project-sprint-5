#include "geometry.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::utils;

class ShapeUtilsTest : public ::testing::Test {
protected:
    static void ExpectDoubleEq(double expected, double actual, double eps = 1e-6) {
        EXPECT_NEAR(expected, actual, eps);
    }
};

TEST_F(ShapeUtilsTest, ParseShapes_MultipleValid) {
    auto shapes = ParseShapes("circle 0 0 1 ; line 0 0 2 0 ; rectangle 1 1 2 2");
    EXPECT_EQ(3, shapes.size());
}

TEST_F(ShapeUtilsTest, ParseShapes_IgnoreInvalid) {
    auto shapes = ParseShapes("circle 0 0 1 ; invalid ; line 0 0 2 0");
    EXPECT_EQ(2, shapes.size());
}

TEST_F(ShapeUtilsTest, ParseShapes_Empty) {
    EXPECT_TRUE(ParseShapes("").empty());
    EXPECT_TRUE(ParseShapes("   ").empty());
}

TEST_F(ShapeUtilsTest, FindAllCollisions_NoCollisions) {
    std::vector<Shape> shapes = {Rectangle(Point2D(0, 0), 1, 1), Rectangle(Point2D(2, 2), 1, 1)};
    auto collisions = FindAllCollisions(shapes);
    EXPECT_TRUE(collisions.empty());
}

TEST_F(ShapeUtilsTest, FindAllCollisions_WithCollisions) {
    std::vector<Shape> shapes = {Circle(Point2D(0, 0), 2), Circle(Point2D(1, 0), 2), Rectangle(Point2D(3, 3), 1, 1)};
    auto collisions = FindAllCollisions(shapes);
    EXPECT_EQ(1, collisions.size()); 
}

TEST_F(ShapeUtilsTest, FindAllCollisions_Empty) { EXPECT_TRUE(FindAllCollisions({}).empty()); }

TEST_F(ShapeUtilsTest, FindHighestShape) {
    std::vector<Shape> shapes = {
        Rectangle(Point2D(0, 0), 1, 1),    
        Circle(Point2D(0, 5), 3),         
        Line(Point2D(0, 0), Point2D(1, 2)) 
    };
    auto highest = FindHighestShape(shapes);
    ASSERT_TRUE(highest.has_value());
    EXPECT_EQ(1, *highest);
}

TEST_F(ShapeUtilsTest, FindMinHeightShape) {
    std::vector<Shape> shapes = {
        Rectangle(Point2D(0, 0), 1, 2),      
        Line(Point2D(0, 0), Point2D(1, 1)),  
        Circle(Point2D(0, 0), 3)             
    };
    auto min_height = FindMinHightShape(shapes);
    ASSERT_TRUE(min_height.has_value());
    EXPECT_EQ(1, *min_height); 
}

TEST_F(ShapeUtilsTest, FindHeight_Empty) {
    EXPECT_FALSE(FindHighestShape({}).has_value());
    EXPECT_FALSE(FindMinHightShape({}).has_value());
}

