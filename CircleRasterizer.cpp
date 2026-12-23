#include "CircleRasterizer.h"
#include <algorithm>
#include <cmath>

namespace {

//! Index of the grid line (column or row) closest to a coordinate.
int nearestLine(double coordinate)
{
    return static_cast<int>(std::floor(coordinate + 0.5));
}

//! Collects each qualifying grid point once.
class PointCollector
{
public:
    explicit PointCollector(int gridSize)
    : _grid(gridSize)
    {
    }
    void add(int column, int row)
    {
        if (_grid.contains(column, row) && !_grid.isSelected(column, row)) {
            _grid.setSelected(column, row, true);
            _points.push_back(GridIndex(column, row));
        }
    }
    const std::vector<GridIndex>& points() const
    {
        return _points;
    }
private:
    PointGrid _grid;
    std::vector<GridIndex> _points;
};

} // namespace

RasterizedCircle rasterizeCircle(const Circle& circle, int gridSize)
{
    RasterizedCircle result;
    if (circle.radius <= 0.0 || gridSize <= 0) {
        return result;
    }

    const double radiusSquared = circle.radius * circle.radius;
    PointCollector collector(gridSize);

    // Walk the grid columns the circle crosses. In each one the circle passes through at most two
    // heights; the qualifying points are the grid rows nearest to those heights.
    for (int column = 0; column < gridSize; ++column) {
        const double dx = column - circle.center.x;
        if (dx * dx > radiusSquared) {
            continue; // the circle does not reach this column
        }
        const double halfChord = std::sqrt(radiusSquared - dx * dx);
        collector.add(column, nearestLine(circle.center.y - halfChord));
        collector.add(column, nearestLine(circle.center.y + halfChord));
    }

    // Do the same for the grid rows. Where the circle is shallow the column walk already finds the
    // points; where it is steep (it moves several rows per column) the row walk does, so together
    // they leave no gaps. Points found by both walks are collected only once.
    for (int row = 0; row < gridSize; ++row) {
        const double dy = row - circle.center.y;
        if (dy * dy > radiusSquared) {
            continue; // the circle does not reach this row
        }
        const double halfChord = std::sqrt(radiusSquared - dy * dy);
        collector.add(nearestLine(circle.center.x - halfChord), row);
        collector.add(nearestLine(circle.center.x + halfChord), row);
    }

    result.points = collector.points();
    for (std::size_t i = 0; i < result.points.size(); ++i) {
        const Vec2 position(result.points[i].column, result.points[i].row);
        const double d = distanceBetween(position, circle.center);
        if (i == 0) {
            result.innerRadius = d;
            result.outerRadius = d;
        } else {
            result.innerRadius = std::min(result.innerRadius, d);
            result.outerRadius = std::max(result.outerRadius, d);
        }
    }
    return result;
}
