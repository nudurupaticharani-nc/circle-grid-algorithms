// Automated checks for the two algorithms (no graphics needed).
// Build and run from the repository root, for example with g++:
//   g++ -std=c++11 -Isrc tests/LogicTests.cpp src/CircleRasterizer.cpp src/CircleFitter.cpp src/PointGrid.cpp -o logic_tests
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <set>
#include "CircleRasterizer.h"
#include "CircleFitter.h"

static int failures = 0;
#define CHECK(c) do { if(!(c)) { std::printf("  FAIL line %d: %s\n", __LINE__, #c); ++failures; } } while(0)

static void asciiGrid(const RasterizedCircle& r, int n) {
    std::set<std::pair<int,int> > s;
    for (size_t i = 0; i < r.points.size(); ++i) s.insert(std::make_pair(r.points[i].column, r.points[i].row));
    for (int y = 0; y < n; ++y) { std::printf("   "); for (int x = 0; x < n; ++x) std::printf("%c ", s.count(std::make_pair(x,y)) ? '#' : '.'); std::printf("\n"); }
}

static void testRasterizer() {
    std::printf("== Rasterizer: show circle centre (9.6,10.3) r=6.4\n");
    asciiGrid(rasterizeCircle(Circle(Vec2(9.6,10.3), 6.4), 20), 20);
    srand(1);
    int cases = 0; double worstDev = 0; size_t minNeighbors = 99;
    for (int t = 0; t < 20000; ++t) {
        double cx = 4 + 12.0*rand()/RAND_MAX, cy = 4 + 12.0*rand()/RAND_MAX;
        double maxR = std::min(std::min(cx, 19-cx), std::min(cy, 19-cy));
        if (maxR < 2.5) continue;
        double r = 2.0 + (maxR-2.0)*rand()/RAND_MAX;
        Circle c(Vec2(cx,cy), r);
        RasterizedCircle R = rasterizeCircle(c, 20);
        ++cases;
        std::set<std::pair<int,int> > S;
        double dev = 0, inner = 1e9, outer = 0;
        for (size_t i = 0; i < R.points.size(); ++i) {
            S.insert(std::make_pair(R.points[i].column, R.points[i].row));
            double d = distanceBetween(Vec2(R.points[i].column, R.points[i].row), c.center);
            dev = std::max(dev, std::fabs(d - r)); inner = std::min(inner, d); outer = std::max(outer, d);
        }
        CHECK(S.size() == R.points.size());              // no duplicates
        CHECK(dev <= 0.5 + 1e-9);                         // each point within half a spacing of the circle
        CHECK(std::fabs(inner - R.innerRadius) < 1e-12 && std::fabs(outer - R.outerRadius) < 1e-12);
        worstDev = std::max(worstDev, dev);
        // ring is closed and gap-free: every point has >=2 selected 8-neighbours
        for (std::set<std::pair<int,int> >::iterator it = S.begin(); it != S.end(); ++it) {
            size_t nb = 0;
            for (int dx=-1; dx<=1; ++dx) for (int dy=-1; dy<=1; ++dy) if ((dx||dy) && S.count(std::make_pair(it->first+dx, it->second+dy))) ++nb;
            minNeighbors = std::min(minNeighbors, nb);
        }
        // coverage: every grid point within 0.5 of the circle is either chosen or has a chosen point right next to it
        // (tested via: number of points >= ~ 2*pi*r/ sqrt(2))
        CHECK(R.points.size() >= (size_t)(2*3.14159*r/1.5));
    }
    std::printf("  %d random circles, worst |dist-r| = %.4f, min 8-neighbours of any point = %zu\n", cases, worstDev, minNeighbors);
    CHECK(minNeighbors >= 2);
    // edge cases
    CHECK(rasterizeCircle(Circle(Vec2(5,5), 0.0), 20).points.empty());
    CHECK(rasterizeCircle(Circle(Vec2(-30,-30), 2.0), 20).points.empty());
    RasterizedCircle big = rasterizeCircle(Circle(Vec2(10,10), 40.0), 20);  // circle bigger than grid, passes outside
    CHECK(big.points.empty());
    RasterizedCircle partial = rasterizeCircle(Circle(Vec2(0,0), 8.0), 20);  // centre on a corner, quarter arc visible
    std::printf("  partial circle centre (0,0) r=8: %zu points\n", partial.points.size()); CHECK(partial.points.size() > 8);
    RasterizedCircle tiny = rasterizeCircle(Circle(Vec2(7,7), 0.2), 20);
    std::printf("  tiny circle on a grid point: %zu point(s), inner=%.2f outer=%.2f\n", tiny.points.size(), tiny.innerRadius, tiny.outerRadius);
}

static void printFit(const char* name, std::vector<Vec2> p) {
    CircleFit f = fitCircle(p);
    std::printf("FIT %s status=%d cx=%.9f cy=%.9f r=%.9f\n", name, (int)f.status, f.circle.center.x, f.circle.center.y, f.circle.radius);
}
static void testFitter() {
    std::printf("== Fitter\n");
    std::vector<Vec2> exact; exact.push_back(Vec2(15,10)); exact.push_back(Vec2(10,15)); exact.push_back(Vec2(5,10)); exact.push_back(Vec2(10,5));
    exact.push_back(Vec2(13,14)); exact.push_back(Vec2(7,6));
    CircleFit f = fitCircle(exact);
    CHECK(f.status == FitStatus::Ok && std::fabs(f.circle.center.x-10)<1e-9 && std::fabs(f.circle.center.y-10)<1e-9 && std::fabs(f.circle.radius-5)<1e-9);
    printFit("exact", exact);
    std::vector<Vec2> three; three.push_back(Vec2(0,0)); three.push_back(Vec2(4,0)); three.push_back(Vec2(0,3));
    f = fitCircle(three); CHECK(f.status==FitStatus::Ok && std::fabs(f.circle.radius-2.5)<1e-9 && std::fabs(f.circle.center.x-2)<1e-9 && std::fabs(f.circle.center.y-1.5)<1e-9);
    printFit("three", three);
    std::vector<Vec2> noisy; noisy.push_back(Vec2(3,4)); noisy.push_back(Vec2(8,3)); noisy.push_back(Vec2(12,9)); noisy.push_back(Vec2(9,15)); noisy.push_back(Vec2(2,11)); noisy.push_back(Vec2(14,5));
    printFit("noisy", noisy);
    std::vector<Vec2> line; for (int i = 0; i < 6; ++i) line.push_back(Vec2(2+i, 3+2*i));
    CHECK(fitCircle(line).status == FitStatus::Degenerate); printFit("line", line);
    std::vector<Vec2> horiz; for (int i = 0; i < 5; ++i) horiz.push_back(Vec2(3+i, 7));
    CHECK(fitCircle(horiz).status == FitStatus::Degenerate);
    std::vector<Vec2> two; two.push_back(Vec2(1,1)); two.push_back(Vec2(5,5));
    CHECK(fitCircle(two).status == FitStatus::TooFewPoints);
    CHECK(fitCircle(std::vector<Vec2>()).status == FitStatus::TooFewPoints);
    std::vector<Vec2> arc; for (int i = 0; i < 5; ++i) { double a = 0.2 + 0.25*i; arc.push_back(Vec2(std::floor(9+7*std::cos(a)+0.5), std::floor(9+7*std::sin(a)+0.5))); }
    printFit("arc", arc);
}

int main() { testRasterizer(); testFitter(); std::printf("\n%s (%d failed checks)\n", failures ? "TESTS FAILED" : "ALL TESTS PASSED", failures); return failures ? 1 : 0; }
