#ifndef PointGrid_h
#define PointGrid_h

#include <cstddef>
#include <vector>
#include "Geometry.h"

//! Column and row of one point in the grid (both 0-based).
struct GridIndex {
    int column;
    int row;
    GridIndex() : column(0), row(0) {}
    GridIndex(int c, int r) : column(c), row(r) {}
};

//! PointGrid stores which points of the square grid are selected (highlighted).
//! The point in column c, row r is located at (c, r) in grid space.
class PointGrid
{
public:
    explicit PointGrid(int size);
    //! Number of points along each side.
    int size() const;
    //! Deselect every point.
    void clear();
    //! True if (column, row) lies inside the grid.
    bool contains(int column, int row) const;
    //! True if the point is inside the grid and selected.
    bool isSelected(int column, int row) const;
    //! Select or deselect a point; indices outside the grid are ignored.
    void setSelected(int column, int row, bool selected);
    //! Flip a point's selection state; returns the new state (false if outside the grid).
    bool toggle(int column, int row);
    //! Number of selected points.
    std::size_t selectedCount() const;
    //! Grid-space positions of all selected points.
    std::vector<Vec2> selectedPositions() const;
    //! Find the grid point closest to a grid-space position. Succeeds only if that point lies
    //! within maxDistance of the position.
    //! \param position     Position in grid space.
    //! \param maxDistance  Largest accepted distance, in grid units.
    //! \param found        Receives the point's indices on success.
    bool findNearest(const Vec2& position, double maxDistance, GridIndex& found) const;
private:
    std::size_t offset(int column, int row) const;
    int _size;
    std::vector<char> _selected;
};

#endif // PointGrid_h
