#include "geometry.hpp"
#include "queries.hpp"
#include "visualization.hpp"  // заголовок с Draw функциями
#include <gtest/gtest.h>

using namespace geometry;
using namespace geometry::visualization;

// Мок-класс для тестирования логики без реальной отрисовки
class VisualizationTest : public ::testing::Test {
protected:
    // Тестовые фигуры
    Shape shapes[6] = {Line(Point2D(0, 0), Point2D(2, 0)), Triangle(Point2D(0, 0), Point2D(2, 0), Point2D(1, 2)),
                       Rectangle(Point2D(0, 0), 2, 1),     RegularPolygon(Point2D(3, 3), 1, 4),
                       Circle(Point2D(5, 5), 1),           Polygon({{0, 3}, {3, 3}, {3, 0}})};

    triangulation::DelaunayTriangle test_triangles[2] = {
        triangulation::DelaunayTriangle(Point2D(0, 0), Point2D(2, 0), Point2D(1, 1)),
        triangulation::DelaunayTriangle(Point2D(2, 0), Point2D(3, 2), Point2D(1, 1))};
};

// === ТЕСТИРОВАНИЕ DrawConfig ===
TEST_F(VisualizationTest, DrawConfig_SetsCorrectProperties) {
    // Тестируем косвенно через вызов Draw - проверяем, что не крашится
    std::vector<Shape> test_shapes = {shapes[0]};
    EXPECT_NO_THROW(Draw(test_shapes));
}

// === ТЕСТИРОВАНИЕ Draw(Shape) ===
TEST_F(VisualizationTest, Draw_Shapes_NoCrash) {
    std::vector<Shape> all_shapes(shapes, shapes + 6);
    EXPECT_NO_THROW(Draw(all_shapes));  // Все типы фигур рисуются без ошибок
}

TEST_F(VisualizationTest, Draw_EmptyShapes) {
    std::vector<Shape> empty;
    EXPECT_NO_THROW(Draw(empty));  // Пустой список - корректно
}

TEST_F(VisualizationTest, Draw_SingleShape) {
    std::vector<Shape> single_shape = {shapes[0]};  // Line
    EXPECT_NO_THROW(Draw(single_shape));
}

// === ТЕСТИРОВАНИЕ Draw(DelaunayTriangle) ===
TEST_F(VisualizationTest, Draw_Triangles_NoCrash) {
    std::vector<triangulation::DelaunayTriangle> tris(test_triangles, test_triangles + 2);
    EXPECT_NO_THROW(Draw(tris));
}

TEST_F(VisualizationTest, Draw_EmptyTriangles) {
    std::vector<triangulation::DelaunayTriangle> empty;
    EXPECT_NO_THROW(Draw(empty));
}

// === ТЕСТИРОВАНИЕ ЛОГИКИ Multilambda ===
TEST_F(VisualizationTest, LinesMethods_ReturnCorrectData) {
    // Проверяем, что .Lines() методы возвращают корректные данные для отрисовки

    // Line
    {
        Line line(Point2D(0, 0), Point2D(2, 0));
        auto lines = line.Lines();
        EXPECT_EQ(2, lines.x.size());
        EXPECT_DOUBLE_EQ(0, lines.x[0]);
        EXPECT_DOUBLE_EQ(2, lines.x[1]);
    }

    // Triangle (замкнутый)
    {
        Triangle tri(Point2D(0, 0), Point2D(2, 0), Point2D(1, 2));
        auto lines = tri.Lines();
        EXPECT_EQ(4, lines.x.size());  // a->b->c->a
    }

    // Rectangle (замкнутый)
    {
        Rectangle rect(Point2D(0, 0), 2, 1);
        auto lines = rect.Lines();
        EXPECT_EQ(5, lines.x.size());  // полный контур
    }

    // Circle
    {
        Circle circle(Point2D(0, 0), 1);
        auto lines = circle.Lines(8);  // 8 точек + замкнутый
        EXPECT_EQ(9, lines.x.size());
    }
}

// === ТЕСТИРОВАНИЕ CENTER ===
TEST_F(VisualizationTest, ShapeCenters_Correct) {
    // Проверяем логику получения центра для нумерации
    EXPECT_DOUBLE_EQ(1.0, std::visit([](auto &s) -> double { return s.Center().x; }, shapes[0]));  // Line
    EXPECT_DOUBLE_EQ(1.0, std::visit([](auto &s) -> double { return s.Center().x; }, shapes[1]));  // Triangle
    EXPECT_DOUBLE_EQ(1.0, std::visit([](auto &s) -> double { return s.Center().x; }, shapes[2]));  // Rectangle
}

// === ИНТЕГРАЦИОННЫЕ ТЕСТЫ ===
TEST_F(VisualizationTest, DrawConfig_HoldOn_EqualAxis) {
    // Косвенная проверка через реальные данные
    std::vector<Shape> mixed_shapes = {
        shapes[0], shapes[4]  // Line + Circle
    };
    EXPECT_NO_THROW(Draw(mixed_shapes));
}

TEST_F(VisualizationTest, Draw_MultipleShapesDifferentTypes) {
    std::vector<Shape> complex_set = {
        shapes[0],  // Line
        shapes[1],  // Triangle
        shapes[4],  // Circle
        shapes[5]   // Polygon
    };
    EXPECT_NO_THROW(Draw(complex_set));
}

TEST_F(VisualizationTest, Draw_Triangulation_WithRealData) {
    using namespace geometry::triangulation;

    std::vector<DelaunayTriangle> delaunay_tris = {DelaunayTriangle(Point2D(0, 0), Point2D(3, 0), Point2D(1, 2)),
                                                   DelaunayTriangle(Point2D(3, 0), Point2D(4, 3), Point2D(1, 2))};

    EXPECT_NO_THROW(Draw(delaunay_tris));
}

// === REGRESSION TESTS ===
TEST_F(VisualizationTest, Draw_ZeroSizeShapes) {
    // Проверка краевых случаев
    std::vector<Shape> edge_cases = {
        Line(Point2D(0, 0), Point2D(0, 0)),     // вырожденная линия (точка)
        Rectangle(Point2D(0, 0), 0.001, 0.001)  // очень маленький прямоугольник
    };
    EXPECT_NO_THROW(Draw(edge_cases));
}
