#pragma once

#include "utils.hpp"
#include "Point.hpp"

template<typename T, Bound C = default_bound<T>>
struct Line {
    using Pt = Point<T, C>;
    using value_type = T;
    static constexpr double bound = C.v;

    Pt a, b;

    Line() {}
    Line(const Pt &_a, const Pt &_b): a(_a), b(_b) {}

    template<typename U, Bound D>
    explicit(geometry_range_check ? !(D.v <= C.v) : std::floating_point<U> && !std::floating_point<T>)
    Line(const Line<U, D> &l): a(l.a), b(l.b) {}

    friend std::ostream &operator<<(std::ostream &o, const Line &l) {
        return o << l.a << "--" << l.b;
    }

    // b - a, with bound 2C
    auto direction() const { return b - a; }

    friend bool parallel(const Line &l1, const Line &l2) {
        return parallel(l1.direction(), l2.direction());
    }
    friend bool same_direction(const Line &l1, const Line &l2) {
        return same_direction(l1.direction(), l2.direction());
    }

    // 1: left, 0: on the line, -1: right
    friend int side(const Pt &p, const Line &l) { return ori(l.a, l.b, p); }

    template<typename F = DefaultFloat<T>>
    friend Point<F> projection(const Pt &p, const Line &l) {
        auto d = l.direction();
        return Point<F>(l.a) + Point<F>(d) * (F(dot(l.a, p, l.b)) / F(dist2(d)));
    }
    template<typename F = DefaultFloat<T>>
    friend Point<F> reflection(const Pt &p, const Line &l) {
        return projection<F>(p, l) * F(2) - Point<F>(p);
    }

    // the lines must not be parallel
    template<typename F = DefaultFloat<T>>
    friend Point<F> line_intersection(const Line &l1, const Line &l2) {
        auto d1 = l1.direction(), d2 = l2.direction();
        return Point<F>(l1.a) + Point<F>(d1) * (F(cross(l2.a, l2.b, l1.a)) / F(cross(d1, d2)));
    }
    // side of the intersection of l1 and l2 relative to l, exact; l1 and l2 must not be parallel
    friend int intersection_side(const Line &l1, const Line &l2, const Line &l) {
        // each cross is at most 8C^2
        using W = Fit<T, 64 * bound * bound * bound * bound>;
        W p0 = cross(l.a, l.b, l2.a), q0 = cross(l.a, l.b, l2.b);
        W p1 = cross(l1.a, l1.b, l2.a), q1 = cross(l1.a, l1.b, l2.b);
        if (sgn(p1, q1) < 0) p1 = -p1, q1 = -q1;
        return sgn(q0 * p1, p0 * q1);
    }

    friend bool point_on_seg(const Pt &p, const Line &l) {
        return side(p, l) == 0 && sgn(dot(p, l.a, l.b)) <= 0;
    }
    friend bool point_strictly_on_seg(const Pt &p, const Line &l) {
        return side(p, l) == 0 && sgn(dot(p, l.a, l.b)) < 0;
    }

    friend bool seg_intersect(const Line &l1, const Line &l2) {
        int s1 = side(l1.a, l2), s2 = side(l1.b, l2);
        if (s1 == 0 && s2 == 0)
            return point_on_seg(l1.a, l2) || point_on_seg(l1.b, l2) ||
                   point_on_seg(l2.a, l1) || point_on_seg(l2.b, l1);
        return s1 * s2 <= 0 && side(l2.a, l1) * side(l2.b, l1) <= 0;
    }
    // a single crossing point that is not an endpoint
    friend bool seg_strictly_intersect(const Line &l1, const Line &l2) {
        return side(l1.a, l2) * side(l1.b, l2) < 0 && side(l2.a, l1) * side(l2.b, l1) < 0;
    }
    // rays from a towards b; parallel rays or meeting at a source don't count
    friend bool ray_intersect(const Line &l1, const Line &l2) {
        int x = sgn(cross(l1.direction(), l2.direction()));
        return x != 0 && side(l1.a, l2) == x && side(l2.a, l1) == -x;
    }

    // exact squared distances: Ratio for integers, T otherwise
    friend auto point_to_line_dist2(const Pt &p, const Line &l) {
        auto c = cross(l.a, l.b, p);
        auto d = dist2(l.direction());
        if constexpr (ExactInt<T>) {
            using R = Ratio<T, 64 * bound * bound * bound * bound, 8 * bound * bound>;
            if (sgn(d) == 0) return R(dist2(p, l.a));
            return R(typename R::Num(c) * c, d);
        } else {
            if (sgn(d) == 0) return T(dist2(p, l.a));
            return T(c * c / d);
        }
    }
    friend auto point_to_seg_dist2(const Pt &p, const Line &l) {
        if (sgn(dot(l.a, p, l.b)) >= 0 && sgn(dot(l.b, p, l.a)) >= 0)
            return point_to_line_dist2(p, l);
        auto e = std::min(dist2(p, l.a), dist2(p, l.b));
        if constexpr (ExactInt<T>) return decltype(point_to_line_dist2(p, l))(e);
        else return T(e);
    }
    friend auto seg_dist2(const Line &l1, const Line &l2) {
        if (seg_intersect(l1, l2)) return decltype(point_to_seg_dist2(l1.a, l2))(0);
        return std::min({point_to_seg_dist2(l1.a, l2), point_to_seg_dist2(l1.b, l2),
                         point_to_seg_dist2(l2.a, l1), point_to_seg_dist2(l2.b, l1)});
    }

    template<typename F = DefaultFloat<T>>
    friend F point_to_line_dist(const Pt &p, const Line &l) {
        if (l.a == l.b) return dist<F>(p, l.a);
        return std::abs(F(cross(l.a, l.b, p))) / dist<F>(l.direction());
    }
    template<typename F = DefaultFloat<T>>
    friend F point_to_seg_dist(const Pt &p, const Line &l) {
        if (sgn(dot(l.a, p, l.b)) >= 0 && sgn(dot(l.b, p, l.a)) >= 0)
            return point_to_line_dist<F>(p, l);
        return std::min(dist<F>(p, l.a), dist<F>(p, l.b));
    }
    template<typename F = DefaultFloat<T>>
    friend F seg_dist(const Line &l1, const Line &l2) {
        if (seg_intersect(l1, l2)) return F(0);
        return std::min({point_to_seg_dist<F>(l1.a, l2), point_to_seg_dist<F>(l1.b, l2),
                         point_to_seg_dist<F>(l2.a, l1), point_to_seg_dist<F>(l2.b, l1)});
    }
};

template<typename P>
struct LineType;
template<typename T, Bound C>
struct LineType<Point<T, C>> {
    using type = Line<T, C>;
};
