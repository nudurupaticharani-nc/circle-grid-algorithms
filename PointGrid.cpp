#include "PointGrid.h"
#include <cmath>

PointGrid::PointGrid(int size)
: _size(size)
, _selected(static_cast<std::size_t>(size) * static_cast<std::size_t>(size), 0)
{
}

int PointGrid::size() const
{
    return _size;
}

void PointGrid::clear()
{
    _selected.assign(_selected.size(), 0);
}

bool PointGrid::contains(int column, int row) const
{
    return column >= 0 && column < _size && row >= 0 && row < _size;
}

bool PointGrid::isSelected(int column, int row) const
{
    return contains(column, row) && _selected[offset(column, row)] != 0;
}

void PointGrid::setSelected(int column, int row, bool selected)
{
    if (contains(column, row)) {
        _selected[offset(column, row)] = selected ? 1 : 0;
    }
}

bool PointGrid::toggle(int column, int row)
{
    if (!contains(column, row)) {
        return false;
    }
    char& flag = _selected[offset(column, row)];
    flag = flag ? 0 : 1;
    return flag != 0;
}

std::size_t PointGrid::selectedCount() const
{
    std::size_t count = 0;
    for (std::size_t i = 0; i < _selected.size(); ++i) {
        if (_selected[i] != 0) {
            ++count;
        }
    }
    return count;
}

std::vector<Vec2> PointGrid::selectedPositions() const
{
    std::vector<Vec2> positions;
    for (int row = 0; row < _size; ++row) {
        for (int column = 0; column < _size; ++column) {
            if (isSelected(column, row)) {
                positions.push_back(Vec2(column, row));
            }
        }
    }
    return positions;
}

bool PointGrid::findNearest(const Vec2& position, double maxDistance, GridIndex& found) const
{
    // The closest grid point to any position is found by rounding each coordinate.
    const int column = static_cast<int>(std::floor(position.x + 0.5));
    const int row = static_cast<int>(std::floor(position.y + 0.5));
    if (!contains(column, row)) {
        return false;
    }
    if (distanceBetween(position, Vec2(column, row)) > maxDistance) {
        return false;
    }
    found = GridIndex(column, row);
    return true;
}

std::size_t PointGrid::offset(int column, int row) const
{
    return static_cast<std::size_t>(row) * static_cast<std::size_t>(_size) + static_cast<std::size_t>(column);
}
