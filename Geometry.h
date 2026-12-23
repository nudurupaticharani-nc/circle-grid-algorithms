#ifndef Geometry_h
#define Geometry_h

#include <cmath>

//! A point (or vector) in 2D. Used for both grid-space and pixel-space coordinates.
struct Vec2 {
    double x;
    double y;
    Vec2() : x(0.0), y(0.0) {}
    Vec2(double px, double py) : x(px), y(py) {}
};

//! A circle given by its center and radius.
struct Circle {
    Vec2 center;
    double radius;
    Circle() : center(), radius(0.0) {}
    Circle(const Vec2& c, double r) : center(c), radius(r) {}
};

//! Euclidean distance between two points.
inline double distanceBetween(const Vec2& a, const Vec2& b)
{
    const double dx = a.x - b.x;
    const double dy = a.y - b.y;
    return std::sqrt(dx * dx + dy * dy);
}

#endif // Geometry_h
