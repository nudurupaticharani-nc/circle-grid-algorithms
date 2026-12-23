#ifndef CircleFitter_h
#define CircleFitter_h

#include <vector>
#include "Geometry.h"

//! Outcome of a circle fit.
enum class FitStatus {
    Ok,             //!< A circle was found.
    TooFewPoints,   //!< Fewer than three points were given; a circle is not determined.
    Degenerate      //!< The points are collinear (or otherwise degenerate); no finite circle fits.
};

//! A fitted circle together with the status of the fit. The circle is meaningful only if status is Ok.
struct CircleFit {
    FitStatus status;
    Circle circle;
    CircleFit() : status(FitStatus::TooFewPoints), circle() {}
};

//! Fit the circle that best matches a set of points in the least-squares sense.
//!
//! A circle is the set of points satisfying x^2 + y^2 + D*x + E*y + F = 0, which is LINEAR in the three
//! unknowns D, E and F. Minimizing the sum over all points of (x^2 + y^2 + D*x + E*y + F)^2 therefore
//! gives a 3x3 linear system (the normal equations), solved here by Gaussian elimination with partial
//! pivoting. The center is (-D/2, -E/2) and the radius sqrt(D^2/4 + E^2/4 - F).
//! The points are shifted so their centroid is at the origin before solving, which keeps the system
//! well conditioned however far the points are from the origin.
//! With exactly three non-collinear points the result is the unique circle through all three.
CircleFit fitCircle(const std::vector<Vec2>& points);

#endif // CircleFitter_h
