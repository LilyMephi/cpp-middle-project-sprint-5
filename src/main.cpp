#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <print>
#include <random>
#include <ranges>

using namespace geometry;

namespace rng = std::ranges;
namespace views = std::ranges::views;

std::string_view GetShapeType(const Shape &shape) {
    return std::visit(
        [](const auto &sh) -> std::string_view {
            using T = std::decay_t<decltype(sh)>;
            if constexpr (std::is_same_v<T, Circle>)
                return "Circle";
            else if constexpr (std::is_same_v<T, Line>)
                return "Line";
            else if constexpr (std::is_same_v<T, Triangle>)
                return "Triangle";
            else if constexpr (std::is_same_v<T, Rectangle>)
                return "Rectangle";
            else if constexpr (std::is_same_v<T, RegularPolygon>)
                return "RegularPolygon";
            else if constexpr (std::is_same_v<T, Polygon>)
                return "Polygon";
            return "Unknown";
        },
        shape);
}

void PrintAllIntersections(const Shape &shape, std::span<const Shape> others) {
    std::println("\n=== Intersections ===");

    /*
     * Используйте ranges чтобы оставить только фигуры,
     * поддерживающие возможность находить пересечения между собой
     *
     * Затем примените монадический интерфейс для обработки результатов:
     *     - Пересечение найдено в точке A между фигурами B и C
     *     - Фигуры B и C не пересекаются
     */

    auto intersection_shapes = others | std::views::filter([](const auto &shape) {
                                   return std::holds_alternative<Circle>(shape) || std::holds_alternative<Line>(shape);
                               });

    std::ranges::for_each(intersection_shapes, [&](const auto &sh) {
        intersections::GetIntersectPoint(shape, sh)
            .transform([&](const Point2D &p) {
                std::print("Пересечение фигур {} и {} найдено в точке ({:.2f}, {:.2f}) между фигурами\n",
                           GetShapeType(shape), GetShapeType(sh), p.x, p.y);
                return p;
            })
            .or_else([]() {
                std::print("Фигуры не пересекаются\n");
                return std::optional<Point2D>{};
            });
    });
}

void PrintDistancesFromPointToShapes(Point2D p, std::span<const Shape> shapes) {
    std::println("\n=== Distance from Point Test ===");

    /*
     * Используйте ranges чтобы выбрать любые 5 фигур из списка.
     * Затем найдите расстояния от заданной точки до всех выбранных фигур.
     * Выведите результат в формате "Расстояние от точки P до фигуры S равно D"
     */
    std::random_device rd;
    std::mt19937 gen(rd());
    std::vector<decltype(shapes)::value_type> sample;
    size_t sz = std::min(5uz, shapes.size());
    sample.reserve(sz);
    std::ranges::sample(shapes, std::back_inserter(sample), sz, gen);
    std::ranges::for_each(sample, [&](const auto &shape) {
        double distance = queries::DistanceToPoint(shape, p);
        std::print("Расстояние от точки ({}, {}) до фигуры {} равно {:.2f}\n", p.x, p.y, GetShapeType(shape), distance);
    });
}

void PerformShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Найти все пересечения между фигурами используя метод Bounding Box
     *     - Найти самую высокую фигуру (чья высота наибольшая)expected
     *     - Вывести расстояние между любыми двумя фигурами, которые поддерживают данную функциональность
     */
    auto res_coll = utils::FindAllCollisions(shapes);
    utils::FindHighestShape(shapes)
        .transform([&](const auto &max_it) {
            std::print("Max Height is {}\n", queries::GetHeight(shapes[max_it]));
            return max_it;
        })
        .or_else([]() {
            std::print("can not find max height\n");
            return std::optional<size_t>{};
        });
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Вывести 3 любые фигуры, которые находятся выше 50.0
     *     - Вывести фигуры с наименьшей и с наибольшей высотами
     */
    std::ranges::for_each(shapes, [](const auto &shape) {
        if (queries::GetHeight(shape) > 3) {
            std::print("find shape with height greater than 3 {}\n", GetShapeType(shape));
        }
    });
    utils::FindHighestShape(shapes)
        .transform([&](const auto &max_it) {
            std::print("Max Height is {}\n", queries::GetHeight(shapes[max_it]));
            return max_it;
        })
        .or_else([]() {
            std::print("can not find max height\n");
            return std::optional<size_t>{};
        });

    utils::FindMinHightShape(shapes)
        .transform([&](const auto &max_it) {
            std::print("Min Heght is {}\n", queries::GetHeight(shapes[max_it]));
            return max_it;
        })
        .or_else([]() {
            std::print("can not find Min height\n");
            return std::optional<size_t>{};
        });
}

int main() {
    std::vector<Shape> shapes = utils::ParseShapes("circle 0 0 1.5; line 1 2 3 4; polygon 0 0 2 5; triangle 0 0 1 0 "
                                                   "0.5 1; polygon 0 0 1 2; badshape; circle 0 0 -1");
    std::println("Parsed {} shapes", shapes.size());

    // Выведите индекс каждой фигуры и её высоту
    for (size_t i = 0; i < shapes.size(); ++i) {
        std::print("Index: {}, Height: {}\n", i, queries::GetHeight(shapes[i]));
    }
    //
    // Вызываем разработанные функции
    //
    PrintAllIntersections(shapes[0], shapes);

    PrintDistancesFromPointToShapes(Point2D{10.0, 10.0}, shapes);

    PerformShapeAnalysis(shapes);

    PerformExtraShapeAnalysis(shapes);

    //
    // Рисуем все фигуры
    //
    // Важно: после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 2ой график
    //
    geometry::visualization::Draw(shapes);

    //
    // Формируем список из вершин всех фигур
    //
    std::vector<Point2D> points;

    std::ranges::for_each(shapes, [&](const auto &shape) { std::visit(queries::PointsExtractor{points}, shape); });

    //
    // Находим список точек, для построения выпуклой оболочки - convex hull - алгоритмом Грэхема
    // Создаём из них объект класса `Polygon` и добавляем его в список shapes
    // Рисуем все фигуры
    //
    auto res_graham = convex_hull::GrahamScan(points);

    if (res_graham.has_value()) {
        shapes.push_back(geometry::Polygon(res_graham.value()));
    } else {
        std::print("Ошибка: {}\n", res_graham.error());
    }

    geometry::visualization::Draw(shapes);
    //
    // после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 3ий график
    //

    {
        std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

        //
        // Используйте список точек points или свой, чтобы
        // выполнить алгоритм триангуляции Делоне алгоритмом Боуэра-Ватсона
        //
        // После успешного завершения алгоритма - выведите результат для проверки
        // используя geometry::visualization::Draw
        //
        auto result = geometry::triangulation::DelaunayTriangulation(points);
        if (result.has_value()) {
            geometry::visualization::Draw(result.value());
        } else {
            std::print("Ошибка: {}\n", result.error());
        }
    }
    return 0;
}