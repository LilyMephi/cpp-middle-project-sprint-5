#pragma once
#include "geometry.hpp"
#include <cmath>
#include <optional>

namespace geometry::intersections {

/*
 * Класс для поиска пересечений между двумя фигурами
 *
 * Требуется организовать возможность нахождения пересечений только для следующих комбинаций фигур:
 *    - Line   & Line
 *    - Line   & Circle
 *    - Circle & Circle
 *
 * Для всех остальных требуется выбросить исключение std::logic_error
 */

class IntersectionVisitor {
    double orient(double x1, double y1, double x2, double y2, double x3, double y3) {
        return (y2 - y1) * (x3 - x2) - (x2 - x1) * (y3 - y2);
    }

public:
    [[nodiscard]] constexpr std::optional<Point2D> operator()(const Line &l1, const Line &l2) noexcept {
        double d1 = orient(l2.start.x, l2.start.y, l2.end.x, l2.end.y, l1.start.x, l1.start.y);
        double d2 = orient(l2.start.x, l2.start.y, l2.end.x, l2.end.y, l1.end.x, l1.end.y);
        double d3 = orient(l1.start.x, l1.start.y, l1.end.x, l1.end.y, l2.start.x, l2.start.y);
        double d4 = orient(l1.start.x, l1.start.y, l1.end.x, l1.end.y, l2.end.x, l2.end.y);

        if (((d1 > 1e-9) != (d2 > 1e-9)) && ((d3 > 1e-9) != (d4 > 1e-9))) {
            double denom =
                (l1.start.x - l1.end.x) * (l2.start.y - l2.end.y) - (l1.start.y - l1.end.y) * (l2.start.x - l2.end.x);
            if (std::abs(denom) < 1e-9)
                return std::nullopt;
            double t = ((l1.start.x - l2.start.x) * (l2.start.y - l2.end.y) -
                        (l1.start.y - l2.start.y) * (l2.start.x - l2.end.x)) /
                       denom;
            return {{l1.start.x + t * (l1.end.x - l1.start.x), l1.start.y + t * (l1.end.y - l1.start.y)}};
        }
        return std::nullopt;
    }

    [[nodiscard]] constexpr std::optional<Point2D> computeLineCircle(const Line &line, const Circle &circle) noexcept {
        double dx = line.end.x - line.start.x, dy = line.end.y - line.start.y;
        double alpha = dx * dx + dy * dy;

        if (alpha < 1e-12) {
            double dist_sq = (line.start.x - circle.center_p.x) * (line.start.x - circle.center_p.x) +
                             (line.start.y - circle.center_p.y) * (line.start.y - circle.center_p.y);
            if (dist_sq <= circle.radius * circle.radius + 1e-9) {
                return line.start;
            }
            return std::nullopt;
        }

        double beta = 2 * ((line.start.x - circle.center_p.x) * dx + (line.start.y - circle.center_p.y) * dy);
        double gamma = (line.start.x - circle.center_p.x) * (line.start.x - circle.center_p.x) +
                       (line.start.y - circle.center_p.y) * (line.start.y - circle.center_p.y) -
                       circle.radius * circle.radius;

        double disc = beta * beta - 4 * alpha * gamma;

        if (disc < -1e-9)
            return std::nullopt;

        double sqrt_disc = std::sqrt(disc);
        double t1 = (-beta + sqrt_disc) / (2 * alpha);
        double t2 = (-beta - sqrt_disc) / (2 * alpha);

        if (std::abs(t1 - t2) < 1e-9) {
            if (t1 >= 0 && t1 <= 1) {
                return Point2D(line.start.x + t1 * dx, line.start.y + t1 * dy);
            }
        } else {
            if (t1 >= 0 && t1 <= 1) {
                return Point2D(line.start.x + t1 * dx, line.start.y + t1 * dy);
            }
            if (t2 >= 0 && t2 <= 1) {
                return Point2D(line.start.x + t2 * dx, line.start.y + t2 * dy);
            }
        }
        return std::nullopt;
    }

    [[nodiscard]] constexpr std::optional<Point2D> operator()(const Circle &circle, const Line &line) noexcept {
        return computeLineCircle(line, circle);
    }

    [[nodiscard]] constexpr std::optional<Point2D> operator()(const Line &line, const Circle &circle) noexcept {
        return computeLineCircle(line, circle);
    }

    [[nodiscard]] constexpr std::optional<Point2D> operator()(const Circle &c1, const Circle &c2) noexcept {
            double dx = c2.center_p.x - c1.center_p.x, dy = c2.center_p.y - c1.center_p.y;
            double d = std::hypot(dx, dy);

            // Проверка условий
            if (d > c1.radius + c2.radius || d < std::abs(c1.radius - c2.radius) || (d == 0 && c1.radius == c2.radius))
                return std::nullopt;

            double a = (c1.radius * c1.radius - c2.radius * c2.radius + d * d) / (2 * d);
            double h = std::sqrt(c1.radius * c1.radius - a * a);

            double px = c1.center_p.x + a * dx / d;
            double py = c1.center_p.y + a * dy / d;

            if (h > 1e-9) {
                return Point2D(px - h * dy / d, py + h * dx / d);
            } else {
                return Point2D(px + h * dy / d, py - h * dx / d);
            }
            return std::nullopt;
    }

    template <typename Shape_1, typename Shape_2>
    [[nodiscard]] constexpr std::optional<Point2D> operator()(Shape_1 &first, Shape_2 &second) {
        throw std::logic_error("Wrong input shape type");
    }

private:
    [[nodiscard]] constexpr double DistanceToLineSegment(Point2D p, Point2D a, Point2D b) noexcept {
        Point2D ab = b - a;
        Point2D ap = p - a;
        double proj = ap.Dot(ab);
        if (proj <= 0)
            return p.DistanceTo(a);
        if (proj >= ab.Dot(ab))
            return p.DistanceTo(b);
        return std::abs(ap.Cross(ab)) / ab.Length();
    }
};

// correctget first poin end return
inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2);
}

}  // namespace geometry::intersections