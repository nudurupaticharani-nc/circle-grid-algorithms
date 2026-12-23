#include "CircleFitter.h"
#include <algorithm>
#include <cmath>

namespace {

const int Unknowns = 3;
//! A pivot smaller than this fraction of the largest matrix entry is treated as zero (singular system).
const double SingularTolerance = 1.0e-10;

//! Solve the augmented 3x4 system [A | b] in place by Gaussian elimination with partial pivoting.
//! Returns false if the matrix is (numerically) singular.
bool solveLinearSystem(double system[Unknowns][Unknowns + 1], double solution[Unknowns])
{
    double largest = 0.0;
    for (int r = 0; r < Unknowns; ++r) {
        for (int c = 0; c < Unknowns; ++c) {
            largest = std::max(largest, std::fabs(system[r][c]));
        }
    }
    if (largest == 0.0) {
        return false;
    }

    // Forward elimination.
    for (int column = 0; column < Unknowns; ++column) {
        // Partial pivoting: bring the row with the largest entry in this column to the diagonal.
        int pivotRow = column;
        for (int r = column + 1; r < Unknowns; ++r) {
            if (std::fabs(system[r][column]) > std::fabs(system[pivotRow][column])) {
                pivotRow = r;
            }
        }
        if (std::fabs(system[pivotRow][column]) <= SingularTolerance * largest) {
            return false;
        }
        if (pivotRow != column) {
            for (int c = 0; c <= Unknowns; ++c) {
                std::swap(system[pivotRow][c], system[column][c]);
            }
        }
        // Eliminate this column from the rows below.
        for (int r = column + 1; r < Unknowns; ++r) {
            const double factor = system[r][column] / system[column][column];
            for (int c = column; c <= Unknowns; ++c) {
                system[r][c] -= factor * system[column][c];
            }
        }
    }

    // Back substitution.
    for (int r = Unknowns - 1; r >= 0; --r) {
        double value = system[r][Unknowns];
        for (int c = r + 1; c < Unknowns; ++c) {
            value -= system[r][c] * solution[c];
        }
        solution[r] = value / system[r][r];
    }
    return true;
}

} // namespace

CircleFit fitCircle(const std::vector<Vec2>& points)
{
    CircleFit fit;
    if (points.size() < 3) {
        fit.status = FitStatus::TooFewPoints;
        return fit;
    }

    // Shift the points so that their centroid is the origin.
    const double count = static_cast<double>(points.size());
    Vec2 centroid;
    for (std::size_t i = 0; i < points.size(); ++i) {
        centroid.x += points[i].x;
        centroid.y += points[i].y;
    }
    centroid.x /= count;
    centroid.y /= count;

    // Accumulate the sums that make up the normal equations.
    double sumU = 0.0, sumV = 0.0, sumUU = 0.0, sumUV = 0.0, sumVV = 0.0;
    double sumQU = 0.0, sumQV = 0.0, sumQ = 0.0; // Q = u^2 + v^2
    for (std::size_t i = 0; i < points.size(); ++i) {
        const double u = points[i].x - centroid.x;
        const double v = points[i].y - centroid.y;
        const double q = u * u + v * v;
        sumU += u;
        sumV += v;
        sumUU += u * u;
        sumUV += u * v;
        sumVV += v * v;
        sumQU += q * u;
        sumQV += q * v;
        sumQ += q;
    }

    // Normal equations for D, E, F:  [sumUU sumUV sumU][D]   [-sumQU]
    //                                [sumUV sumVV sumV][E] = [-sumQV]
    //                                [sumU  sumV  n   ][F]   [-sumQ ]
    double system[Unknowns][Unknowns + 1] = {
        { sumUU, sumUV, sumU,  -sumQU },
        { sumUV, sumVV, sumV,  -sumQV },
        { sumU,  sumV,  count, -sumQ  }
    };
    double solution[Unknowns] = { 0.0, 0.0, 0.0 };
    if (!solveLinearSystem(system, solution)) {
        fit.status = FitStatus::Degenerate;
        return fit;
    }

    const double centerU = -solution[0] / 2.0;
    const double centerV = -solution[1] / 2.0;
    const double radiusSquared = centerU * centerU + centerV * centerV - solution[2];
    if (!(radiusSquared > 0.0)) {
        fit.status = FitStatus::Degenerate;
        return fit;
    }

    fit.status = FitStatus::Ok;
    fit.circle = Circle(Vec2(centroid.x + centerU, centroid.y + centerV), std::sqrt(radiusSquared));
    return fit;
}
