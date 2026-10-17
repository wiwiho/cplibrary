---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: Geometry/Point.hpp
    title: Geometry/Point.hpp
  - icon: ':question:'
    path: Geometry/utils.hpp
    title: Geometry/utils.hpp
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Geometry/Circle.hpp
    title: Geometry/Circle.hpp
  - icon: ':warning:'
    path: Geometry/HalfPlaneIntersection.hpp
    title: Geometry/HalfPlaneIntersection.hpp
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_A_intersection_of_circles.test.cpp
    title: test/aoj/CGL_7_A_intersection_of_circles.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_D_cross_points_of_a_circle_and_a_line.test.cpp
    title: test/aoj/CGL_7_D_cross_points_of_a_circle_and_a_line.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_E_cross_points_of_circles.test.cpp
    title: test/aoj/CGL_7_E_cross_points_of_circles.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_F_tangent_to_a_circle.test.cpp
    title: test/aoj/CGL_7_F_tangent_to_a_circle.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_G_common_tangent.test.cpp
    title: test/aoj/CGL_7_G_common_tangent.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_H_intersection_of_a_circle_and_a_polygon.test.cpp
    title: test/aoj/CGL_7_H_intersection_of_a_circle_and_a_polygon.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_I_area_of_intersection_between_two_circles.test.cpp
    title: test/aoj/CGL_7_I_area_of_intersection_between_two_circles.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Geometry/Line.hpp\"\n\n#line 2 \"Geometry/utils.hpp\"\n\n\
    template <typename T>\nusing DefaultFloat = std::conditional_t<std::is_floating_point_v<T>,\
    \ T, double>;\n\ntemplate<typename T>\ninline constexpr T default_eps = []() {\n\
    \    if constexpr (std::integral<T>)\n        return T(0);\n    else if constexpr\
    \ (std::is_same_v<T, float>)\n        return T(1e-6);\n    else if constexpr (std::is_same_v<T,\
    \ double>)\n        return T(1e-9);\n    else if constexpr (std::is_same_v<T,\
    \ long double>)\n        return T(1e-12);\n    else {\n        static_assert(false,\
    \ \"Default eps not available for this type.\");\n        return T{};\n    }\n\
    }();\n\n// eps for Ret, reuse eps if Ret is the same as T\ntemplate<typename Ret,\
    \ typename T, T eps>\ninline constexpr Ret eps_for = std::is_same_v<T, Ret> ?\
    \ eps : default_eps<Ret>;\n\n// integer type twice as wide as T, at most __int128\n\
    template<typename T>\nusing WideInt = std::conditional_t<(sizeof(T) <= 4), long\
    \ long, __int128>;\n#line 2 \"Geometry/Point.hpp\"\n\n#line 4 \"Geometry/Point.hpp\"\
    \n\ntemplate<typename T, T eps = default_eps<T>, typename MulT = T>\nstruct Point\
    \ {\n    using value_type = T;\n    using mul_type = MulT;\n    static constexpr\
    \ T eps_val = eps;\n\n    T x, y;\n    Point(): x(0), y(0) {}\n    Point(T _x,\
    \ T _y): x(_x), y(_y) {}\n\n    template<typename U, U _eps, typename _MulT>\n\
    \    Point(const Point<U, _eps, _MulT> &other): x(static_cast<T>(other.x)), y(static_cast<T>(other.y))\
    \ {}\n\n    static int sign(auto x) { return (x > eps) - (x < -eps); }\n    static\
    \ int cmp(auto x, auto y) { return sign(x - y); }\n\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const Point &p) {\n        return o << '(' << p.x << ',' << p.y << ')';\n\
    \    }\n\n    friend std::strong_ordering operator<=>(const Point &a, const Point\
    \ &b) {\n        if (auto res = cmp(a.x, b.x); res != 0)\n            return res\
    \ <=> 0;\n        return cmp(a.y, b.y) <=> 0;\n    }\n    friend bool operator==(const\
    \ Point &a, const Point &b) {\n        return cmp(a.x, b.x) == 0 && cmp(a.y, b.y)\
    \ == 0;\n    }\n\n    Point operator-() const { return Point(-x, -y); }\n\n  \
    \  Point &operator+=(const Point &p) {\n        x += p.x, y += p.y;\n        return\
    \ *this;\n    }\n    Point &operator-=(const Point &p) {\n        x -= p.x, y\
    \ -= p.y;\n        return *this;\n    }\n    Point &operator*=(T v) {\n      \
    \  x *= v, y *= v;\n        return *this;\n    }\n    Point &operator/=(T v) {\n\
    \        x /= v, y /= v;\n        return *this;\n    }\n\n    friend Point operator+(const\
    \ Point &a, const Point &b) { return Point(a) += b; }\n    friend Point operator-(const\
    \ Point &a, const Point &b) { return Point(a) -= b; }\n    friend Point operator*(const\
    \ Point &p, T v) { return Point(p) *= v; }\n    friend Point operator/(const Point\
    \ &p, T v) { return Point(p) /= v; }\n\n    friend MulT dot(const Point &a, const\
    \ Point &b) {\n        return MulT(a.x) * MulT(b.x) + MulT(a.y) * MulT(b.y);\n\
    \    }\n    friend MulT cross(const Point &a, const Point &b) {\n        return\
    \ MulT(a.x) * MulT(b.y) - MulT(a.y) * MulT(b.x);\n    }\n    friend MulT abs2(const\
    \ Point &p) {\n        return dot(p, p);\n    }\n    friend MulT dist2(const Point\
    \ &a, const Point &b) {\n        return abs2(a - b);\n    }\n\n    template<typename\
    \ Ret = DefaultFloat<T>>\n    friend Ret abs(const Point &a) {\n        return\
    \ std::sqrt(static_cast<Ret>(abs2(a))); \n    }\n    template<typename Ret = DefaultFloat<T>>\n\
    \    friend Ret dist(const Point &a, const Point &b) {\n        return abs<Ret>(a\
    \ - b); \n    }\n    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret,\
    \ T, eps>, typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> normal(const\
    \ Point &a) {\n        return Point<Ret, _eps, _MulT>(a) / abs<Ret>(a);\n    }\n\
    \n    friend MulT area(const Point &a, const Point &b, const Point &c) {\n   \
    \     return cross(b - a, c - a);\n    }\n    friend int ori(const Point &a, const\
    \ Point &b, const Point &c) {\n        return sign(area(a, b, c));\n    }\n  \
    \  friend bool collinear(const Point &a, const Point &b, const Point &c) {\n \
    \       return ori(a, b, c) == 0;\n    }\n    friend bool parallel(const Point\
    \ &a, const Point &b) {\n        return sign(cross(a, b)) == 0;\n    }\n    friend\
    \ bool same_direction(const Point &a, const Point &b) {\n        return parallel(a,\
    \ b) && sign(dot(a, b)) > 0;\n    }\n\n    friend Point rotate90(const Point &p)\
    \ {\n        return Point(-p.y, p.x);\n    }\n    friend Point rotate270(const\
    \ Point &p) {\n        return rotate90(-p);\n    }\n    template<typename Ret\
    \ = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>\n\
    \    friend Point<Ret, _eps, _MulT> rotate(const Point &p, Ret ang) {\n      \
    \  return Point<Ret, _eps, _MulT>(Ret(p.x) * std::cos(ang) - Ret(p.y) * std::sin(ang),\
    \ Ret(p.x) * std::sin(ang) + Ret(p.y) * std::cos(ang));\n    }\n    template<typename\
    \ Ret = DefaultFloat<T>>\n    friend Ret angle(const Point &p) {\n        return\
    \ std::atan2(Ret(p.y), Ret(p.x));\n    }\n\n    friend bool _between_angle(const\
    \ Point &o, const Point &a, const Point &b, const Point &p, int strict) {\n  \
    \      return ori(o, a, p) >= strict && ori(o, p, b) >= strict;\n    }\n    //\
    \ whether op located between the counter-clockwise interval of oa and ob\n   \
    \ friend bool between_angle(const Point &o, const Point &a, const Point &b, const\
    \ Point &p, int strict) {\n        if (ori(o, a, b) >= 0) return _between_angle(o,\
    \ a, b, p, strict);\n        return !_between_angle(o, b, a, p, !strict);\n  \
    \  }\n};\n#line 5 \"Geometry/Line.hpp\"\n\ntemplate<typename T, T eps = default_eps<T>,\
    \ typename MulT = T>\nstruct Line {\n    using Pt = Point<T, eps, MulT>;\n   \
    \ using value_type = T;\n    using mul_type = MulT;\n    static constexpr T eps_val\
    \ = eps;\n    \n    Pt a, b;\n    \n    Line() {}\n    Line(const Pt &_a, const\
    \ Pt &_b): a(_a), b(_b) {}\n\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const Line &ln) {\n        return o << ln.a << \"--\" << ln.b;\n    }\n\n\
    \    Pt direction() const {\n        return b - a;\n    }\n\n    friend bool parallel(const\
    \ Line &l1, const Line &l2) {\n        return parallel(l1.direction(), l2.direction());\n\
    \    }\n    friend bool same_direction(const Line &l1, const Line &l2) {\n   \
    \     return same_direction(l1.direction(), l2.direction());\n    }\n\n    template<typename\
    \ Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>\n\
    \    friend Point<Ret, _eps, _MulT> projection(const Pt &p, const Line &l) {\n\
    \        using RetP = Point<Ret, _eps, _MulT>;\n        auto d = l.direction();\n\
    \        return RetP(l.a) + RetP(d) * (Ret(dot(p - l.a, d)) / Ret(abs2(d)));\n\
    \    }\n    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T,\
    \ eps>, typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> reflection(const\
    \ Pt &p, const Line &l) {\n        using RetP = Point<Ret, _eps, _MulT>;\n   \
    \     return projection<Ret, _eps, _MulT>(p, l) * Ret(2) - RetP(p);\n    }\n\n\
    \    template<typename Ret = DefaultFloat<T>>\n    friend Ret point_to_line_dist(const\
    \ Pt &p, const Line &l) {\n        if (l.a == l.b) { return dist<Ret>(p, l.a);\
    \ }\n        return std::abs(cross(l.a - l.b, l.a - p)) / abs<Ret>(l.direction());\n\
    \    }\n\n    friend int side(const Pt &p, const Line &l) {\n        return ori(l.a,\
    \ l.b, p);\n    }\n\n    // better use integers if you don't need exact coordinate\n\
    \    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>,\
    \ typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> line_intersection(const\
    \ Line &l1, const Line &l2) {\n        using RetP = Point<Ret, _eps, _MulT>;\n\
    \        auto d1 = l1.direction(), d2 = l2.direction();\n        return RetP(l1.a)\
    \ - RetP(d1) * (Ret(cross(d2, l1.a - l2.a)) / Ret(cross(d2, d1)));\n    }\n\n\
    \    // l <= r is not explicitly required\n    static bool between(auto m, auto\
    \ l, auto r) {\n        return Pt::cmp(l, m) == 0 || Pt::cmp(m, r) == 0 || (l\
    \ < m) != (r < m);\n    }\n    friend bool point_on_seg(const Pt &p, const Line\
    \ &l) {\n        return side(p, l) == 0 && between(p.x, l.a.x, l.b.x) && between(p.y,\
    \ l.a.y, l.b.y);\n    }\n    friend bool point_strictly_on_seg(const Pt &p, const\
    \ Line &l) {\n        auto d = l.direction();\n        return side(p, l) == 0\
    \ && Pt::sign(dot(p - l.a, d)) * Pt::sign(dot(p - l.b, d)) < 0;\n    }\n\n   \
    \ static bool overlap(auto l1, auto r1, auto l2, auto r2) {\n        if (l1 >\
    \ r1) { std::swap(l1, r1); }\n        if (l2 > r2) { std::swap(l2, r2); }\n  \
    \      return Pt::cmp(r1, l2) != -1 && Pt::cmp(r2, l1) != -1;\n    }\n    friend\
    \ bool seg_intersect(const Line &l1, const Line &l2) {\n        return overlap(l1.a.x,\
    \ l1.b.x, l2.a.x, l2.b.x) && overlap(l1.a.y, l1.b.y, l2.a.y, l2.b.y) &&\n    \
    \           side(l1.a, l2) * side(l1.b, l2) <= 0 &&\n               side(l2.a,\
    \ l1) * side(l2.b, l1) <= 0;\n    }\n    // parallel intersecting is false\n \
    \   friend bool seg_strictly_intersect(const Line &l1, const Line &l2) {\n   \
    \     return side(l1.a, l2) * side(l1.b, l2) < 0 &&\n               side(l2.a,\
    \ l1) * side(l2.b, l1) < 0;\n    }\n    // parallel or intersect at source doesn't\
    \ count\n    friend bool ray_intersect(const Line &l1, const Line &l2) {\n   \
    \     int x = Pt::sign(cross(l1.direction(), l2.direction()));\n        return\
    \ x == 0 ? false : side(l1.a, l2) == x && side(l2.a, l1) == -x;\n    }\n\n   \
    \ template<typename Ret = DefaultFloat<T>>\n    friend Ret point_to_seg_dist(const\
    \ Pt &p, const Line &l) {\n        auto d = l.direction();\n        if (Pt::sign(dot(p\
    \ - l.a, d)) >= 0 && Pt::sign(dot(p - l.b, d)) <= 0)\n            return point_to_line_dist<Ret>(p,\
    \ l);\n        return std::min(dist<Ret>(p, l.a), dist<Ret>(p, l.b));\n    }\n\
    \    template<typename Ret = DefaultFloat<T>>\n    friend Ret seg_dist(const Line\
    \ &l1, const Line &l2) {\n        if (seg_intersect(l1, l2)) { return Ret(0);\
    \ }\n        return std::min({point_to_seg_dist<Ret>(l1.a, l2), point_to_seg_dist<Ret>(l1.b,\
    \ l2),\n                    point_to_seg_dist<Ret>(l2.a, l1), point_to_seg_dist<Ret>(l2.b,\
    \ l1)});\n    }\n};\n\ntemplate<typename PointType>\nstruct LineType;\n\ntemplate<typename\
    \ T, T eps, typename MulT>\nstruct LineType<Point<T, eps, MulT>> {\n    using\
    \ type = Line<T, eps, MulT>;\n};\n"
  code: "#pragma once\n\n#include \"utils.hpp\"\n#include \"Point.hpp\"\n\ntemplate<typename\
    \ T, T eps = default_eps<T>, typename MulT = T>\nstruct Line {\n    using Pt =\
    \ Point<T, eps, MulT>;\n    using value_type = T;\n    using mul_type = MulT;\n\
    \    static constexpr T eps_val = eps;\n    \n    Pt a, b;\n    \n    Line() {}\n\
    \    Line(const Pt &_a, const Pt &_b): a(_a), b(_b) {}\n\n    friend std::ostream\
    \ &operator<<(std::ostream &o, const Line &ln) {\n        return o << ln.a <<\
    \ \"--\" << ln.b;\n    }\n\n    Pt direction() const {\n        return b - a;\n\
    \    }\n\n    friend bool parallel(const Line &l1, const Line &l2) {\n       \
    \ return parallel(l1.direction(), l2.direction());\n    }\n    friend bool same_direction(const\
    \ Line &l1, const Line &l2) {\n        return same_direction(l1.direction(), l2.direction());\n\
    \    }\n\n    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret,\
    \ T, eps>, typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> projection(const\
    \ Pt &p, const Line &l) {\n        using RetP = Point<Ret, _eps, _MulT>;\n   \
    \     auto d = l.direction();\n        return RetP(l.a) + RetP(d) * (Ret(dot(p\
    \ - l.a, d)) / Ret(abs2(d)));\n    }\n    template<typename Ret = DefaultFloat<T>,\
    \ Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>\n    friend Point<Ret,\
    \ _eps, _MulT> reflection(const Pt &p, const Line &l) {\n        using RetP =\
    \ Point<Ret, _eps, _MulT>;\n        return projection<Ret, _eps, _MulT>(p, l)\
    \ * Ret(2) - RetP(p);\n    }\n\n    template<typename Ret = DefaultFloat<T>>\n\
    \    friend Ret point_to_line_dist(const Pt &p, const Line &l) {\n        if (l.a\
    \ == l.b) { return dist<Ret>(p, l.a); }\n        return std::abs(cross(l.a - l.b,\
    \ l.a - p)) / abs<Ret>(l.direction());\n    }\n\n    friend int side(const Pt\
    \ &p, const Line &l) {\n        return ori(l.a, l.b, p);\n    }\n\n    // better\
    \ use integers if you don't need exact coordinate\n    template<typename Ret =\
    \ DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>\n  \
    \  friend Point<Ret, _eps, _MulT> line_intersection(const Line &l1, const Line\
    \ &l2) {\n        using RetP = Point<Ret, _eps, _MulT>;\n        auto d1 = l1.direction(),\
    \ d2 = l2.direction();\n        return RetP(l1.a) - RetP(d1) * (Ret(cross(d2,\
    \ l1.a - l2.a)) / Ret(cross(d2, d1)));\n    }\n\n    // l <= r is not explicitly\
    \ required\n    static bool between(auto m, auto l, auto r) {\n        return\
    \ Pt::cmp(l, m) == 0 || Pt::cmp(m, r) == 0 || (l < m) != (r < m);\n    }\n   \
    \ friend bool point_on_seg(const Pt &p, const Line &l) {\n        return side(p,\
    \ l) == 0 && between(p.x, l.a.x, l.b.x) && between(p.y, l.a.y, l.b.y);\n    }\n\
    \    friend bool point_strictly_on_seg(const Pt &p, const Line &l) {\n       \
    \ auto d = l.direction();\n        return side(p, l) == 0 && Pt::sign(dot(p -\
    \ l.a, d)) * Pt::sign(dot(p - l.b, d)) < 0;\n    }\n\n    static bool overlap(auto\
    \ l1, auto r1, auto l2, auto r2) {\n        if (l1 > r1) { std::swap(l1, r1);\
    \ }\n        if (l2 > r2) { std::swap(l2, r2); }\n        return Pt::cmp(r1, l2)\
    \ != -1 && Pt::cmp(r2, l1) != -1;\n    }\n    friend bool seg_intersect(const\
    \ Line &l1, const Line &l2) {\n        return overlap(l1.a.x, l1.b.x, l2.a.x,\
    \ l2.b.x) && overlap(l1.a.y, l1.b.y, l2.a.y, l2.b.y) &&\n               side(l1.a,\
    \ l2) * side(l1.b, l2) <= 0 &&\n               side(l2.a, l1) * side(l2.b, l1)\
    \ <= 0;\n    }\n    // parallel intersecting is false\n    friend bool seg_strictly_intersect(const\
    \ Line &l1, const Line &l2) {\n        return side(l1.a, l2) * side(l1.b, l2)\
    \ < 0 &&\n               side(l2.a, l1) * side(l2.b, l1) < 0;\n    }\n    // parallel\
    \ or intersect at source doesn't count\n    friend bool ray_intersect(const Line\
    \ &l1, const Line &l2) {\n        int x = Pt::sign(cross(l1.direction(), l2.direction()));\n\
    \        return x == 0 ? false : side(l1.a, l2) == x && side(l2.a, l1) == -x;\n\
    \    }\n\n    template<typename Ret = DefaultFloat<T>>\n    friend Ret point_to_seg_dist(const\
    \ Pt &p, const Line &l) {\n        auto d = l.direction();\n        if (Pt::sign(dot(p\
    \ - l.a, d)) >= 0 && Pt::sign(dot(p - l.b, d)) <= 0)\n            return point_to_line_dist<Ret>(p,\
    \ l);\n        return std::min(dist<Ret>(p, l.a), dist<Ret>(p, l.b));\n    }\n\
    \    template<typename Ret = DefaultFloat<T>>\n    friend Ret seg_dist(const Line\
    \ &l1, const Line &l2) {\n        if (seg_intersect(l1, l2)) { return Ret(0);\
    \ }\n        return std::min({point_to_seg_dist<Ret>(l1.a, l2), point_to_seg_dist<Ret>(l1.b,\
    \ l2),\n                    point_to_seg_dist<Ret>(l2.a, l1), point_to_seg_dist<Ret>(l2.b,\
    \ l1)});\n    }\n};\n\ntemplate<typename PointType>\nstruct LineType;\n\ntemplate<typename\
    \ T, T eps, typename MulT>\nstruct LineType<Point<T, eps, MulT>> {\n    using\
    \ type = Line<T, eps, MulT>;\n};\n"
  dependsOn:
  - Geometry/utils.hpp
  - Geometry/Point.hpp
  isVerificationFile: false
  path: Geometry/Line.hpp
  requiredBy:
  - Geometry/HalfPlaneIntersection.hpp
  - Geometry/Circle.hpp
  timestamp: '2026-10-17 20:59:26+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/aoj/CGL_7_I_area_of_intersection_between_two_circles.test.cpp
  - test/aoj/CGL_7_G_common_tangent.test.cpp
  - test/aoj/CGL_7_E_cross_points_of_circles.test.cpp
  - test/aoj/CGL_7_A_intersection_of_circles.test.cpp
  - test/aoj/CGL_7_F_tangent_to_a_circle.test.cpp
  - test/aoj/CGL_7_H_intersection_of_a_circle_and_a_polygon.test.cpp
  - test/aoj/CGL_7_D_cross_points_of_a_circle_and_a_line.test.cpp
documentation_of: Geometry/Line.hpp
layout: document
redirect_from:
- /library/Geometry/Line.hpp
- /library/Geometry/Line.hpp.html
title: Geometry/Line.hpp
---
