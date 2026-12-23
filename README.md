# Circle Grid Algorithms

Two small geometry algorithms in C++, with automated tests and write-up:

1. **Circle rasterization** - which points of a coarse grid best represent a circle whose center and radius are
   arbitrary real numbers?
2. **Least-squares circle fit** - which circle best fits a set of selected grid points?

Both are used by two small interactive OpenGL/GLUT demos (pictures below). This repository contains the
algorithms, the tests and the documentation; the rendering code of the demos is not included.

![Overview](docs/images/overview.png)

## What the algorithms do

**Rasterization** (`src/CircleRasterizer.*`). For a circle given in grid space (center and radius are not
snapped or rounded) it returns the grid points that trace the circle, plus the radii of the inner and outer
circles that bound them. It walks only the grid columns and rows the circle crosses and takes the nearest grid
line at each crossing, so the work is O(N) for an N x N grid rather than O(N^2). Every returned point lies within
half a grid spacing of the circle, there are no duplicates, and for circles inside the grid the points form a
closed ring without gaps.

**Circle fit** (`src/CircleFitter.*`). A circle satisfies `x^2 + y^2 + D x + E y + F = 0`, which is linear in
`D, E, F`. Least squares on that equation gives a 3 x 3 system, solved by Gaussian elimination with partial
pivoting after shifting the points to their centroid. It reports "too few points" (fewer than 3) and
"degenerate" (collinear points) instead of returning a bad circle.

See [docs/ALGORITHMS.md](docs/ALGORITHMS.md) for the details, edge cases and limitations.

| Rasterization | Circle fit |
|---|---|
| ![Rasterization](docs/images/rasterization.png) | ![Circle fit](docs/images/circle_fit.png) |

## Layout

| Path | Contents |
|---|---|
| `src/Geometry.h` | `Vec2`, `Circle`, distance helper |
| `src/PointGrid.*` | Selected points of the grid and nearest-point lookup |
| `src/CircleRasterizer.*` | Rasterization algorithm |
| `src/CircleFitter.*` | Least-squares circle fit |
| `tests/LogicTests.cpp` | Automated checks of both algorithms |
| `docs/ALGORITHMS.md` | Algorithm notes |

The algorithm code has no graphics dependencies.

## Build and run the tests

With g++ (C++11), from the repository root:

```
g++ -std=c++11 -Isrc tests/LogicTests.cpp src/CircleRasterizer.cpp src/CircleFitter.cpp src/PointGrid.cpp -o logic_tests
./logic_tests
```

With Visual Studio, open a *Developer Command Prompt* in the repository root:

```
cl /EHsc /I src tests\LogicTests.cpp src\CircleRasterizer.cpp src\CircleFitter.cpp src\PointGrid.cpp /Fe:logic_tests.exe
logic_tests.exe
```

### What the tests check

* 20,000 random circles: no duplicate points, every point within 0.5 grid spacing of the circle (worst case
  seen: 0.4999), inner/outer radii correct, and every point has at least two neighbours (closed ring).
* Edge cases: zero radius, circles outside or larger than the grid, a circle centered on a grid corner, a tiny circle.
* Circle fit: exact circle recovered from points on it, the circumcircle of three points, collinear points and
  too few points reported correctly. The fit also matched an independent NumPy least-squares solve to 9 decimals.

The random test originally exposed gaps in the first version of the rasterizer (at the boundaries between the
shallow and steep parts of a circle); both walks now cover the whole grid.

## Limitations

* The fit minimizes algebraic error, which tends to give slightly smaller circles for noisy points or short arcs.
  Refining it with a few Gauss-Newton steps on the true distances would be the natural next step.

## Development note

Developed with assistance from an AI assistant (Claude) for design discussion and code; built, run and tested by
the author.
