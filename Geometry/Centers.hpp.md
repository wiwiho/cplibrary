---
data:
  _extendedDependsOn:
  - icon: ':question:'
    path: Geometry/Point.hpp
    title: Geometry/Point.hpp
  - icon: ':question:'
    path: Geometry/utils.hpp
    title: Geometry/utils.hpp
  _extendedRequiredBy: []
  _extendedVerifiedWith:
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_B_incircle_of_a_triangle.test.cpp
    title: test/aoj/CGL_7_B_incircle_of_a_triangle.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_C_circumscribed_circle_of_a_triangle.test.cpp
    title: test/aoj/CGL_7_C_circumscribed_circle_of_a_triangle.test.cpp
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':heavy_check_mark:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Geometry/Centers.hpp\"\n\n#line 2 \"Geometry/utils.hpp\"\
    \n\ntemplate <typename T>\nusing DefaultFloat = std::conditional_t<std::is_floating_point_v<T>,\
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
    \  }\n};\n#line 5 \"Geometry/Centers.hpp\"\n\ntemplate<typename Pt, typename Ret\
    \ = DefaultFloat<typename Pt::value_type>>\nusing FloatPoint = Point<Ret, eps_for<Ret,\
    \ typename Pt::value_type, Pt::eps_val>>;\n\n// radius = 2 * area / perimeter\n\
    template<typename Pt, typename RetPt = FloatPoint<Pt>>\nRetPt incenter(const Pt\
    \ &a, const Pt &b, const Pt &c) {\n    using Ret = typename RetPt::value_type;\n\
    \    Ret la = dist<Ret>(b, c), lb = dist<Ret>(c, a), lc = dist<Ret>(a, b);\n \
    \   return (RetPt(a) * la + RetPt(b) * lb + RetPt(c) * lc) / (la + lb + lc);\n\
    }\n\ntemplate<typename Pt, typename RetPt = FloatPoint<Pt>>\nRetPt circumcenter(const\
    \ Pt &a, const Pt &b, const Pt &c) {\n    using Ret = typename RetPt::value_type;\n\
    \    RetPt ba(b - a), ca(c - a);\n    Ret db = abs2(ba), dc = abs2(ca), d = 2\
    \ * cross(ba, ca);\n    return RetPt(a) - RetPt(ba.y * dc - ca.y * db, ca.x *\
    \ db - ba.x * dc) / d;\n}\n\n// H = A + B + C - 2O\ntemplate<typename Pt, typename\
    \ RetPt = FloatPoint<Pt>>\nRetPt orthocenter(const Pt &a, const Pt &b, const Pt\
    \ &c) {\n    using Ret = typename RetPt::value_type;\n    return RetPt(a + b +\
    \ c) - circumcenter<Pt, RetPt>(a, b, c) * Ret(2);\n}\n\n// whether q is in the\
    \ circumcircle of counterclockwise a, b, c; -1: in, 0: on, 1: out\n// MulT of\
    \ Pt should hold O(C^4)\ntemplate<typename Pt>\nint point_in_circumcircle(const\
    \ Pt &a, const Pt &b, const Pt &c, const Pt &q) {\n    Pt x = a - q, y = b - q,\
    \ z = c - q;\n    auto det = abs2(x) * cross(y, z) + abs2(y) * cross(z, x) + abs2(z)\
    \ * cross(x, y);\n    return -Pt::sign(det);\n}\n"
  code: "#pragma once\n\n#include \"utils.hpp\"\n#include \"Point.hpp\"\n\ntemplate<typename\
    \ Pt, typename Ret = DefaultFloat<typename Pt::value_type>>\nusing FloatPoint\
    \ = Point<Ret, eps_for<Ret, typename Pt::value_type, Pt::eps_val>>;\n\n// radius\
    \ = 2 * area / perimeter\ntemplate<typename Pt, typename RetPt = FloatPoint<Pt>>\n\
    RetPt incenter(const Pt &a, const Pt &b, const Pt &c) {\n    using Ret = typename\
    \ RetPt::value_type;\n    Ret la = dist<Ret>(b, c), lb = dist<Ret>(c, a), lc =\
    \ dist<Ret>(a, b);\n    return (RetPt(a) * la + RetPt(b) * lb + RetPt(c) * lc)\
    \ / (la + lb + lc);\n}\n\ntemplate<typename Pt, typename RetPt = FloatPoint<Pt>>\n\
    RetPt circumcenter(const Pt &a, const Pt &b, const Pt &c) {\n    using Ret = typename\
    \ RetPt::value_type;\n    RetPt ba(b - a), ca(c - a);\n    Ret db = abs2(ba),\
    \ dc = abs2(ca), d = 2 * cross(ba, ca);\n    return RetPt(a) - RetPt(ba.y * dc\
    \ - ca.y * db, ca.x * db - ba.x * dc) / d;\n}\n\n// H = A + B + C - 2O\ntemplate<typename\
    \ Pt, typename RetPt = FloatPoint<Pt>>\nRetPt orthocenter(const Pt &a, const Pt\
    \ &b, const Pt &c) {\n    using Ret = typename RetPt::value_type;\n    return\
    \ RetPt(a + b + c) - circumcenter<Pt, RetPt>(a, b, c) * Ret(2);\n}\n\n// whether\
    \ q is in the circumcircle of counterclockwise a, b, c; -1: in, 0: on, 1: out\n\
    // MulT of Pt should hold O(C^4)\ntemplate<typename Pt>\nint point_in_circumcircle(const\
    \ Pt &a, const Pt &b, const Pt &c, const Pt &q) {\n    Pt x = a - q, y = b - q,\
    \ z = c - q;\n    auto det = abs2(x) * cross(y, z) + abs2(y) * cross(z, x) + abs2(z)\
    \ * cross(x, y);\n    return -Pt::sign(det);\n}\n"
  dependsOn:
  - Geometry/utils.hpp
  - Geometry/Point.hpp
  isVerificationFile: false
  path: Geometry/Centers.hpp
  requiredBy: []
  timestamp: '2026-10-17 20:59:26+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/aoj/CGL_7_B_incircle_of_a_triangle.test.cpp
  - test/aoj/CGL_7_C_circumscribed_circle_of_a_triangle.test.cpp
documentation_of: Geometry/Centers.hpp
layout: document
redirect_from:
- /library/Geometry/Centers.hpp
- /library/Geometry/Centers.hpp.html
title: Geometry/Centers.hpp
---
