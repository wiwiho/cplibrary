#pragma once

#include "utils.hpp"
#include "Point.hpp"

template<typename T, T eps = default_eps<T>, typename MulT = T>
struct Line {
    using Pt = Point<T, eps, MulT>;
    using value_type = T;
    using mul_type = MulT;
    // holds the product of two cross products
    using wide_mul_type = std::conditional_t<std::integral<T>, WideInt<MulT>, MulT>;
    static constexpr T eps_val = eps;
    
    Pt a, b;
    
    Line() {}
    Line(const Pt &_a, const Pt &_b): a(_a), b(_b) {}

    template<typename U, U _eps, typename _MulT>
    Line(const Line<U, _eps, _MulT> &other): a(other.a), b(other.b) {}

    friend std::ostream &operator<<(std::ostream &o, const Line &ln) {
        return o << ln.a << "--" << ln.b;
    }

    Pt direction() const {
        return b - a;
    }

    friend bool parallel(const Line &l1, const Line &l2) {
        return parallel(l1.direction(), l2.direction());
    }
    friend bool same_direction(const Line &l1, const Line &l2) {
        return same_direction(l1.direction(), l2.direction());
    }

    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend Point<Ret, _eps, _MulT> projection(const Pt &p, const Line &l) {
        using RetP = Point<Ret, _eps, _MulT>;
        auto d = l.direction();
        return RetP(l.a) + RetP(d) * (Ret(dot(p - l.a, d)) / Ret(dist2(d)));
    }
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend Point<Ret, _eps, _MulT> reflection(const Pt &p, const Line &l) {
        using RetP = Point<Ret, _eps, _MulT>;
        return projection<Ret, _eps, _MulT>(p, l) * Ret(2) - RetP(p);
    }

    template<typename Ret = DefaultFloat<T>>
    friend Ret point_to_line_dist(const Pt &p, const Line &l) {
        if (l.a == l.b) { return dist<Ret>(p, l.a); }
        return std::abs(Ret(cross(l.a - l.b, l.a - p))) / dist<Ret>(l.direction());
    }
    // squared distances are exact with the default Ret, but comparing two of them needs O(C^6)
    template<typename Ret = DefaultRational<T, MulT>>
    friend Ret point_to_line_dist2(const Pt &p, const Line &l) {
        if (l.a == l.b) { return Ret(dist2(p, l.a)); }
        Ret c(cross(l.direction(), p - l.a));
        return c * c / Ret(dist2(l.direction()));
    }

    friend int side(const Pt &p, const Line &l) {
        return ori(l.a, l.b, p);
    }

    // better use integers if you don't need exact coordinate
    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>
    friend Point<Ret, _eps, _MulT> line_intersection(const Line &l1, const Line &l2) {
        using RetP = Point<Ret, _eps, _MulT>;
        auto d1 = l1.direction(), d2 = l2.direction();
        return RetP(l1.a) - RetP(d1) * (Ret(cross(d2, l1.a - l2.a)) / Ret(cross(d2, d1)));
    }
    // side of the intersection of l1 and l2 relative to l, without computing the intersection
    // l1 and l2 shouldn't be parallel, _MulT should hold the product of two cross products
    template<typename _MulT = wide_mul_type>
    friend int intersection_side(const Line &l1, const Line &l2, const Line &l) {
        auto area_pair = [](const Line &a, const Line &b) {
            return std::pair(cross(a.direction(), b.a - a.a), cross(a.direction(), b.b - a.a));
        };
        auto [a02x, a02y] = area_pair(l, l2);
        auto [a12x, a12y] = area_pair(l1, l2);
        if (Pt::cmp(a12x, a12y) < 0) a12x *= -1, a12y *= -1;
        return Pt::cmp(_MulT(a02y) * _MulT(a12x), _MulT(a02x) * _MulT(a12y));
    }

    // l <= r is not explicitly required
    static bool between(auto m, auto l, auto r) {
        return Pt::cmp(l, m) == 0 || Pt::cmp(m, r) == 0 || (l < m) != (r < m);
    }
    friend bool point_on_seg(const Pt &p, const Line &l) {
        return side(p, l) == 0 && between(p.x, l.a.x, l.b.x) && between(p.y, l.a.y, l.b.y);
    }
    friend bool point_strictly_on_seg(const Pt &p, const Line &l) {
        auto d = l.direction();
        return side(p, l) == 0 && Pt::sign(dot(p - l.a, d)) * Pt::sign(dot(p - l.b, d)) < 0;
    }

    static bool overlap(auto l1, auto r1, auto l2, auto r2) {
        if (l1 > r1) { std::swap(l1, r1); }
        if (l2 > r2) { std::swap(l2, r2); }
        return Pt::cmp(r1, l2) != -1 && Pt::cmp(r2, l1) != -1;
    }
    friend bool seg_intersect(const Line &l1, const Line &l2) {
        return overlap(l1.a.x, l1.b.x, l2.a.x, l2.b.x) && overlap(l1.a.y, l1.b.y, l2.a.y, l2.b.y) &&
               side(l1.a, l2) * side(l1.b, l2) <= 0 &&
               side(l2.a, l1) * side(l2.b, l1) <= 0;
    }
    // parallel intersecting is false
    friend bool seg_strictly_intersect(const Line &l1, const Line &l2) {
        return side(l1.a, l2) * side(l1.b, l2) < 0 &&
               side(l2.a, l1) * side(l2.b, l1) < 0;
    }
    // parallel or intersect at source doesn't count
    friend bool ray_intersect(const Line &l1, const Line &l2) {
        int x = Pt::sign(cross(l1.direction(), l2.direction()));
        return x == 0 ? false : side(l1.a, l2) == x && side(l2.a, l1) == -x;
    }

    template<typename Ret = DefaultFloat<T>>
    friend Ret point_to_seg_dist(const Pt &p, const Line &l) {
        auto d = l.direction();
        if (Pt::sign(dot(p - l.a, d)) >= 0 && Pt::sign(dot(p - l.b, d)) <= 0)
            return point_to_line_dist<Ret>(p, l);
        return std::min(dist<Ret>(p, l.a), dist<Ret>(p, l.b));
    }
    template<typename Ret = DefaultRational<T, MulT>>
    friend Ret point_to_seg_dist2(const Pt &p, const Line &l) {
        auto d = l.direction();
        if (Pt::sign(dot(p - l.a, d)) >= 0 && Pt::sign(dot(p - l.b, d)) <= 0)
            return point_to_line_dist2<Ret>(p, l);
        return Ret(std::min(dist2(p, l.a), dist2(p, l.b)));
    }
    template<typename Ret = DefaultFloat<T>>
    friend Ret seg_dist(const Line &l1, const Line &l2) {
        if (seg_intersect(l1, l2)) { return Ret(0); }
        return std::min({point_to_seg_dist<Ret>(l1.a, l2), point_to_seg_dist<Ret>(l1.b, l2),
                    point_to_seg_dist<Ret>(l2.a, l1), point_to_seg_dist<Ret>(l2.b, l1)});
    }
    // Ret should hold O(C^6) since the results are compared
    template<typename Ret = DefaultRational<T, MulT>>
    friend Ret seg_dist2(const Line &l1, const Line &l2) {
        if (seg_intersect(l1, l2)) { return Ret(0); }
        return std::min({point_to_seg_dist2<Ret>(l1.a, l2), point_to_seg_dist2<Ret>(l1.b, l2),
                    point_to_seg_dist2<Ret>(l2.a, l1), point_to_seg_dist2<Ret>(l2.b, l1)});
    }
};

template<typename PointType>
struct LineType;

template<typename T, T eps, typename MulT>
struct LineType<Point<T, eps, MulT>> {
    using type = Line<T, eps, MulT>;
};
