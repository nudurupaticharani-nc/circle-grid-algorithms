# Algorithm notes

## 1. Spaces and conventions

Everything is computed in **grid space**: the point in column `c` and row `r` is at exactly `(c, r)`, so
neighbouring points are 1.0 apart whatever size the grid is drawn at. The interactive demos convert between grid
space and screen pixels only when drawing. Y points down in both spaces. Circle centers and radii are `double`
and are never snapped or rounded before the algorithms run.

## 2. Rasterization - which grid points represent a circle

### Definition

For a circle with center `C` and radius `r`, a grid point qualifies if it is the **grid point closest to the
circle along a grid line the circle crosses**:

* for every grid **column** the circle crosses (at most twice), take the grid row nearest to each crossing;
* for every grid **row** the circle crosses (at most twice), take the grid column nearest to each crossing.

### Algorithm

```
for each column c in 0..N-1:
    dx = c - Cx;  if dx*dx > r*r: skip
    h  = sqrt(r*r - dx*dx)
    mark (c, round(Cy - h)) and (c, round(Cy + h))
for each row  r in 0..N-1:
    dy = row - Cy;  if dy*dy > r*r: skip
    w  = sqrt(r*r - dy*dy)
    mark (round(Cx - w), row) and (round(Cx + w), row)
(marks outside the grid are ignored; a point marked twice is kept once)
```

### Why both passes

Near the top and bottom the circle is shallow: it moves less than one row per column, so the column pass
finds one point per column and the points are connected. Near the left and right the circle is steep: it moves
several rows per column, so the column pass alone would leave gaps; there the row pass finds one point per row.
Where the circle is shallow the row pass finds the same points as the column pass, and vice versa, so
duplicates are merged and the result is a thin closed ring. (An earlier version limited each pass to its own
45-degree sector; a random test found gaps right at the sector boundaries, which is why both passes now run over
all columns and rows.)

### Properties

* **Efficiency:** `2N` columns/rows are visited, so the work is O(N) for an N x N grid, instead of O(N^2) for
  testing every point against the circle.
* **Closeness:** a selected point is never more than half a grid spacing from the circle
  (`| distance(point, C) - r | <= 0.5`). This follows from rounding to the nearest line.
* **Connectedness:** the selected points form a closed, gap-free ring (every point has at least two selected
  neighbours among its 8 neighbours) when the circle lies inside the grid.

### Inner and outer circles

Both are concentric with the original circle. The inner radius is the distance from `C` to the closest
highlighted point and the outer radius the distance to the farthest one, so every highlighted point lies in the
ring between them, and the ring is as thin as possible for the chosen center.

### Edge cases

* Zero radius (a click without a drag), or a circle that reaches no grid point: nothing is highlighted and a
  message says so.
* A circle partly or mostly outside the grid: only the columns/rows inside the grid are visited, and marks
  outside it are discarded, so just the visible arc is highlighted.
* A tiny circle around a grid point highlights that single point.

## 3. Circle fit - best-fit circle

### Model

A circle is the set of points with `x^2 + y^2 + D x + E y + F = 0`. This is **linear in D, E, F**. Minimizing
the sum of the squared left-hand sides over all selected points `(x_i, y_i)` gives the normal equations (3 x 3):

```
[ sum x^2   sum xy   sum x ] [D]   [ -sum (x^2+y^2) x ]
[ sum xy    sum y^2  sum y ] [E] = [ -sum (x^2+y^2) y ]
[ sum x     sum y    n     ] [F]   [ -sum (x^2+y^2)   ]
```

The center is `(-D/2, -E/2)` and the radius `sqrt(D^2/4 + E^2/4 - F)`.

### Numerical care

* The points are first shifted so their centroid is at the origin (and the center is shifted back at the end),
  which keeps the matrix well conditioned wherever the points are.
* The 3 x 3 system is solved with **Gaussian elimination with partial pivoting**: in each column the row with
  the largest entry becomes the pivot row. A pivot smaller than 1e-10 times the largest matrix entry means the
  matrix is singular.

### Edge cases

* **Fewer than 3 points:** a circle is not determined; a message asks for more points.
* **Collinear points** (for example all in one row, column or diagonal): the matrix is singular, so no circle fits;
  a message says the points lie on a straight line.
* **Exactly 3 non-collinear points:** the result is the unique circle through them.
* If the radius computed would not be positive, the fit is reported as degenerate.

### Limitation and possible improvement

Least squares on the algebraic error is simple and solved exactly, but it is not the same as minimizing the
true distances `(distance(point, center) - r)^2`. For noisy points, or points on a short arc, it tends to return
a slightly smaller circle. (For example, selecting a ring of 8 points plus its center point gave radius 3.89
for a ring of radius about 4.) The usual improvement is to refine this result with a few Gauss-Newton
iterations on the geometric error; the algebraic fit makes a good starting point.

### Verification

The implementation was checked against an independent least-squares solve (NumPy) on noisy and arc-shaped point
sets; centers and radii agreed to 9 decimal places. Points sampled exactly on a circle return that circle.

## 4. The interactive demos

Two small demos (screenshots in the README) use these algorithms. In the first, dragging with the mouse sets the
circle's center (mouse-down point) and radius (distance to the mouse); on release the rasterizer runs and the
result is shown. In the second, clicking toggles the grid point nearest to the click (if the click is within half
a grid spacing of it), `G` runs the fit and `C` clears. All positions are rounded to whole pixels only at the
moment of drawing.
