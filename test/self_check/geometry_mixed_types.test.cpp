#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/Point.hpp"
#include "Geometry/Line.hpp"
#include "Geometry/Circle.hpp"
#include "Geometry/Centers.hpp"
#include "Geometry/PolarAngle.hpp"
#include "Geometry/Polygon.hpp"
#include "Geometry/Convex.hpp"
#include "Geometry/ConvexHull.hpp"
#include "Geometry/HalfPlaneIntersection.hpp"
#include "Geometry/ClosedHalfPlaneIntersection.hpp"
#include "Misc/Views.hpp"

std::mt19937 rng(7122);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

using Pi = Point<int>;
using Pl = Point<long long, 1e6>;   // another integer type and bound
using Pd = Point<double>;
using Li = Line<int>;
using Ll = Line<long long, 1e6>;
using Ld = Line<double>;

int main() {
    // types of the common conversion
    static_assert(std::same_as<decltype(as_common(Li(), Ll())), std::tuple<Line<long long, 1e9>, Line<long long, 1e9>>>);
    static_assert(std::same_as<decltype(as_common(Pi(), Ld())), std::tuple<Pd, Ld>>);
    static_assert(std::same_as<decltype(as_common<double>(Li(), Ll())), std::tuple<Ld, Ld>>);
    static_assert(std::same_as<decltype(cross(Pi(), Pl(), Pd())), double>);
    static_assert(std::same_as<decltype(cross(Pi(), Pl(), Pl())), long long>);
    // the ratio uses the largest bound, not the bound of the line
    static_assert(std::same_as<decltype(point_to_line_dist2(Pi(), Line<int, 10>())),
                               Ratio<int, 64e36, 8e18>>);
    static_assert(std::same_as<decltype(point_to_line_dist2<double>(Pi(), Li())), double>);
    static_assert(std::same_as<decltype(line_intersection(Li(), Ll())), Pd>);
    static_assert(std::same_as<decltype(line_intersection<long double>(Li(), Ll())), Point<long double>>);

    // scalar products follow the common type, in both orders
    static_assert(std::same_as<decltype(Pi() * 1.5), Pd>);
    static_assert(std::same_as<decltype(1.5 * Pi()), Pd>);
    static_assert(std::same_as<decltype(Pi() / 2.0), Pd>);
    static_assert(std::same_as<decltype(Pi() * 2), Pi>);
    static_assert(std::same_as<decltype(2LL * Pi()), Point<long long, 1e9>>);
    static_assert(std::same_as<decltype(Point<float>() * 2.0), Pd>);
    static_assert(std::same_as<decltype(Point<double, 5>() * 2.0), Point<double, 5>>);
    {
        Pi p(3, -5);
        assert((p * 1.5 == Pd(4.5, -7.5)) && (0.5 * p == Pd(1.5, -2.5)) && (p / 2.0 == Pd(1.5, -2.5)));
        assert((p / 2 == Pi(1, -2)) && (2 * p == Pi(6, -10)));
        Pi q = p;
        q *= 1.5;   // like int x *= 1.5: computed in double, then truncated
        assert(q == Pi(4, -7));
        q /= 2.0;
        assert(q == Pi(2, -3));
        Pd r(1, 2);
        r *= 3;
        assert(r == Pd(3, 6));
    }

    for (int it = 0; it < 100000; it++) {
        int m = rnd(1, 6);
        auto rp = [&] { return Pi(rnd(-m, m), rnd(-m, m)); };
        Pi a = rp(), b = rp(), c = rp(), d = rp(), p = rp();
        Li l1(a, b), l2(c, d);
        Ll m2(l2);
        Ld d2(l2);
        Pd pd(p);
        Pl pl(p);

        assert(cross(a, pl, pd) == cross(a, p, p) && cross(Pd(a), b, pl) == cross(a, b, p));
        assert(ori(a, Pl(b), pd) == ori(a, b, p));
        assert(dot(Pd(a), b, pl) == dot(a, b, p));
        assert(polar_compare(b - a, Pd(c - a)) == polar_compare(b - a, c - a));
        if (a != b && a != c)
            assert(between_angle(a, Pl(b), Pd(c), p, true) == between_angle(a, b, c, p, true));

        // lines with points and lines of other types
        assert(side(pd, l1) == side(p, l1) && side(pl, d2) == side(p, l2));
        assert(point_on_seg(pd, l1) == point_on_seg(p, l1));
        if (c != d) assert(point_on_line(pl, d2) == point_on_line(p, l2));
        assert(seg_intersect(l1, m2) == seg_intersect(l1, l2) && seg_intersect(l1, d2) == seg_intersect(l1, l2));
        assert(seg_intersect<double>(l1, l2) == seg_intersect(l1, l2));
        assert(seg_strictly_intersect(m2, l1) == seg_strictly_intersect(l2, l1));
        assert(ray_intersect(l1, d2) == ray_intersect(l1, l2));
        if (a != b) {
            assert(line_seg_intersect(l1, m2) == line_seg_intersect(l1, l2));
            assert(line_seg_strictly_intersect<double>(l1, l2) == line_seg_strictly_intersect(l1, l2));
        }
        if (a != b) {
            // comparing ratios needs 512C^6, so use small bounds
            assert(point_to_seg_dist2(Point<long long, 100>(p), Line<int, 10>(l1)) ==
                   point_to_seg_dist2(Point<int, 100>(p), Line<int, 100>(l1)));
            assert(std::abs(point_to_seg_dist2(pd, l1) - double(point_to_seg_dist2(p, l1))) < 1e-9);
            assert(std::abs(point_to_seg_dist(pl, l1) - point_to_seg_dist(p, l1)) < 1e-9);
        }
        if (a != b && c != d) {
            assert(seg_dist2(Line<int, 10>(l1), Line<long long, 100>(l2)) ==
                   seg_dist2(Line<int, 100>(l1), Line<int, 100>(l2)));
            if (!parallel(l1, l2)) {
                Li l3(p, rp());
                if (l3.a != l3.b) {
                    assert(intersection_side(l1, m2, Ld(l3)) == intersection_side(l1, l2, l3));
                    assert(intersection_side<double>(l1, l2, l3) == intersection_side(l1, l2, l3));
                    assert(line_contain(l3, Ll(l1), l2) == line_contain(l3, l1, l2));
                    assert(intersection_side_relaxed(l1, m2, Ld(l3)) == intersection_side_relaxed(l1, l2, l3));
                    assert(intersection_side_relaxed<double>(l1, l2, l3) == intersection_side_relaxed(l1, l2, l3));
                    assert(intersection_side_relaxed(Ll(l1), l2, l3) == intersection_side_relaxed(l1, l2, l3));
                }
            }
        }

        // circles
        Circle<int> c1(a, rnd(0, m)), c2(c, rnd(0, m));
        Circle<double> e2(c2);
        Circle<long long, 1e6> f2(c2);
        assert(point_to_circle(pd, c1) == point_to_circle(p, c1));
        assert(point_to_circle(pl, e2) == point_to_circle(p, c2));
        if (c1 != c2) {
            assert(count_common_tangents(c1, e2) == count_common_tangents(c1, c2));
            assert(count_common_tangents(f2, c1) == count_common_tangents(c2, c1));
            assert(circle_in_circle(c1, f2) == circle_in_circle(c1, c2));
        }
        if (a != b) assert(seg_circle_intersect(Ll(l1), c2) == seg_circle_intersect(l1, c2));
        if (ori(a, b, c) > 0) assert(point_in_circumcircle(a, Pl(b), Pd(c), p) == point_in_circumcircle(a, b, c, p));
        assert(centroid(a, Pl(b), pd) == centroid(a, b, p));
        if (c1 != c2) {
            assert(external_tangent(c1, f2).size() == external_tangent(c1, c2).size());
            assert(internal_tangent(e2, c1).size() == internal_tangent(c2, c1).size());
        }

        // polygons with query points of other types
        std::vector<Pi> pts(rnd(1, 8));
        for (auto &q : pts) q = rp();
        auto hull = get_convex_hull(pts) | vw::index_into(pts) | vw::to_vector;
        assert(point_to_polygon(pd, pts) == point_to_polygon(p, pts));
        if (int i = rnd(0, std::ssize(hull) - 1); std::ssize(hull) >= 3 && p != hull[i])
            assert(vertex_ray_inside(hull, i, pl, true) == vertex_ray_inside(hull, i, p, true));
        assert(point_to_convex(pd, hull) == point_to_convex(p, hull));
        assert(point_to_convex(pl, hull) == point_to_convex(p, hull));
        if (std::ssize(hull) >= 2 && point_to_convex(p, hull) == 1) {
            auto [i, j] = convex_tangents(pd, hull);
            for (auto &q : hull) assert(ori(p, hull[i], q) >= 0 && ori(p, hull[j], q) <= 0);
        }
        if (std::ssize(hull) >= 3 && a != b)
            assert(line_convex_intersection(Ld(l1), hull) == line_convex_intersection(l1, hull));
    }

    // exact predicates that need more than __int128 for Line<long long> can be computed in double
    {
        using L = Line<long long>;
        L l1(L::Pt(0, 0), L::Pt(2, 2)), l2(L::Pt(0, 2), L::Pt(2, 0)), l(L::Pt(0, 0), L::Pt(1, 0));
        assert(intersection_side<double>(l1, l2, l) == 1);
        assert(point_to_seg_dist2<double>(L::Pt(1, 3), l) == 9);
    }
}
