#ifndef CircleRasterizer_h
#define CircleRasterizer_h

#include <vector>
#include "Geometry.h"
#include "PointGrid.h"

//! Result of rasterizing a circle onto the point grid.
struct RasterizedCircle {
    //! Grid points that best represent the circle (no duplicates).
    std::vector<GridIndex> points;
    //! Distance from the circle center to the closest highlighted point.
    double innerRadius;
    //! Distance from the circle center to the farthest highlighted point.
    double outerRadius;
    RasterizedCircle() : points(), innerRadius(0.0), outerRadius(0.0) {}
};

//! Find the grid points that best represent a circle.
//!
//! The circle is given in grid space, so its center is NOT snapped to a grid point and its radius is
//! not rounded. A grid point qualifies when it is the grid point nearest to the circle along a grid
//! line that the circle crosses:
//!  - for every grid column the circle crosses (at most twice), the grid row nearest to each crossing;
//!  - for every grid row the circle crosses (at most twice), the grid column nearest to each crossing.
//! The column walk finds the points where the circle is shallow and the row walk those where it is
//! steep; either alone would leave gaps, together they give a closed ring of connected points.
//! Only 2 * gridSize columns/rows are visited (O(N)) instead of testing all N * N points, and every
//! selected point stays within half a grid spacing of the circle.
//! The inner and outer circles are concentric with the original and pass through the closest and
//! farthest highlighted points, so every highlighted point lies between them.
//! \param circle    Circle in grid space.
//! \param gridSize  Number of points along each side of the grid.
RasterizedCircle rasterizeCircle(const Circle& circle, int gridSize);

#endif // CircleRasterizer_h
