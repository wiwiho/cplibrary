---
data:
  _extendedDependsOn:
  - icon: ':heavy_check_mark:'
    path: Geometry/Point.hpp
    title: Geometry/Point.hpp
  - icon: ':heavy_check_mark:'
    path: Geometry/utils.hpp
    title: Geometry/utils.hpp
  - icon: ':heavy_check_mark:'
    path: Numeric/Fraction.hpp
    title: Numeric/Fraction.hpp
  - icon: ':heavy_check_mark:'
    path: Numeric/i128.hpp
    title: Numeric/i128.hpp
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
    #line 2 \"Numeric/Fraction.hpp\"\n\n#line 2 \"Numeric/i128.hpp\"\n\ninline char\
    \ *u128_to_chars(char *e, unsigned __int128 x) {\n    constexpr unsigned long\
    \ long B = 10000000000000000000ULL;\n    while (x >= B) {\n        unsigned long\
    \ long r = x % B;\n        x /= B;\n        for (int i = 0; i < 19; i++) *--e\
    \ = char('0' + r % 10), r /= 10;\n    }\n    unsigned long long r = x;\n    do\
    \ *--e = char('0' + r % 10), r /= 10; while (r);\n    return e;\n}\n\ninline std::ostream\
    \ &operator<<(std::ostream &o, unsigned __int128 x) {\n    char buf[40], *e =\
    \ buf + 40, *p = u128_to_chars(e, x);\n    return o << std::string_view(p, e -\
    \ p);\n}\ninline std::ostream &operator<<(std::ostream &o, __int128 x) {\n   \
    \ char buf[41], *e = buf + 41, *p = u128_to_chars(e, x < 0 ? -(unsigned __int128)x\
    \ : x);\n    if (x < 0) *--p = '-';\n    return o << std::string_view(p, e - p);\n\
    }\n\ninline std::istream &operator>>(std::istream &i, unsigned __int128 &x) {\n\
    \    std::string s;\n    if (!(i >> s)) return i;\n    x = 0;\n    for (char c\
    \ : s) if (c != '+') x = x * 10 + (c - '0');\n    return i;\n}\ninline std::istream\
    \ &operator>>(std::istream &i, __int128 &x) {\n    std::string s;\n    if (!(i\
    \ >> s)) return i;\n    unsigned __int128 u = 0;\n    for (char c : s) if (c !=\
    \ '-' && c != '+') u = u * 10 + (c - '0');\n    x = s[0] == '-' ? -u : u;\n  \
    \  return i;\n}\n#line 4 \"Numeric/Fraction.hpp\"\n\ntemplate<typename T, bool\
    \ use_gcd = false>\nstruct Fraction {\n    T n, d;\n\n    // std::gcd doesn't\
    \ accept class types such as BigInt\n    static constexpr T gcd(T a, T b) {\n\
    \        while (b != T(0)) a = std::exchange(b, a % b);\n        return a < T(0)\
    \ ? -a : a;\n    }\n\n    // allows implicit conversion from built-in integers\
    \ when T is a class type such as BigInt\n    template<std::integral I>\n    constexpr\
    \ Fraction(I _n): n(_n), d(1) {}\n    constexpr Fraction(T _n = 0, T _d = 1):\
    \ n(_n), d(_d) {\n        if constexpr (use_gcd) {\n            T g = gcd(n, d);\n\
    \            n /= g, d /= g;\n        }\n        if (d < 0) n = -n, d = -d;\n\
    \    }\n    template<typename U, bool _use_gcd>\n    explicit(!std::is_convertible_v<U,\
    \ T>) constexpr Fraction(const Fraction<U, _use_gcd> &other): Fraction(T(other.n),\
    \ T(other.d)) {}\n\n    Fraction simplified() const {\n        T g = gcd(n, d);\n\
    \        return Fraction(n / g, d / g);\n    }\n\n    Fraction operator+() const\
    \ { return *this; }\n    Fraction operator-() const { return Fraction(-n, d);\
    \ }\n\n    Fraction &operator+=(const Fraction &b) {\n        if (d == b.d) return\
    \ *this = Fraction(n + b.n, d);\n        return *this = Fraction(n * b.d + b.n\
    \ * d, d * b.d);\n    }\n    Fraction &operator-=(const Fraction &b) {\n     \
    \   if (d == b.d) return *this = Fraction(n - b.n, d);\n        return *this =\
    \ Fraction(n * b.d - b.n * d, d * b.d);\n    }\n    Fraction &operator*=(const\
    \ Fraction &b) { return *this = Fraction(n * b.n, d * b.d); }\n    Fraction &operator/=(const\
    \ Fraction &b) {\n        if (d == b.d) return *this = Fraction(n, b.n);\n   \
    \     return *this = Fraction(n * b.d, d * b.n);\n    }\n\n    friend Fraction\
    \ operator+(const Fraction &a, const Fraction &b) { return Fraction(a) += b; }\n\
    \    friend Fraction operator-(const Fraction &a, const Fraction &b) { return\
    \ Fraction(a) -= b; }\n    friend Fraction operator*(const Fraction &a, const\
    \ Fraction &b) { return Fraction(a) *= b; }\n    friend Fraction operator/(const\
    \ Fraction &a, const Fraction &b) { return Fraction(a) /= b; }\n\n    friend bool\
    \ operator==(const Fraction &a, const Fraction &b) {\n        if constexpr (use_gcd)\
    \ return a.n == b.n && a.d == b.d;\n        else return a.d == b.d ? a.n == b.n\
    \ : a.n * b.d == b.n * a.d;\n    }\n    friend std::strong_ordering operator<=>(const\
    \ Fraction &a, const Fraction &b) {\n        if (a.d == b.d) return a.n <=> b.n;\n\
    \        return a.n * b.d <=> b.n * a.d;\n    }\n\n    // rounded toward zero\n\
    \    T val() const { return n / d; }\n    T floor() const { return n / d - (n\
    \ % d != 0 && n < 0); }\n    T ceil() const { return n / d + (n % d != 0 && n\
    \ > 0); }\n\n    template<std::floating_point F>\n    explicit constexpr operator\
    \ F() const { return F(n) / F(d); }\n\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const Fraction &v) {\n        o << v.n;\n        if (v.d != 1) o << '/'\
    \ << v.d;\n        return o;\n    }\n};\n#line 4 \"Geometry/utils.hpp\"\n\ntemplate\
    \ <typename T>\nusing DefaultFloat = std::conditional_t<std::is_floating_point_v<T>,\
    \ T, double>;\n\ntemplate<typename T>\ninline constexpr T default_eps = []() {\n\
    \    if constexpr (!std::is_floating_point_v<T>)\n        return T(0);\n    else\
    \ if constexpr (std::is_same_v<T, float>)\n        return T(1e-6);\n    else if\
    \ constexpr (std::is_same_v<T, double>)\n        return T(1e-9);\n    else if\
    \ constexpr (std::is_same_v<T, long double>)\n        return T(1e-12);\n    else\
    \ {\n        static_assert(false, \"Default eps not available for this type.\"\
    );\n        return T{};\n    }\n}();\n\ntemplate<typename Ret, typename T, T eps>\n\
    inline constexpr Ret eps_for = []() {\n    if constexpr (std::is_same_v<T, Ret>)\n\
    \        return eps;\n    else\n        return default_eps<Ret>;\n}();\n\ntemplate<typename\
    \ T>\nusing WideInt = std::conditional_t<(sizeof(T) <= 4), long long, __int128>;\n\
    \n// exact type for rational results such as squared distances\ntemplate<typename\
    \ T, typename MulT>\nusing DefaultRational = std::conditional_t<std::integral<T>,\
    \ Fraction<WideInt<MulT>>, MulT>;\n#line 2 \"Geometry/Point.hpp\"\n\n#line 4 \"\
    Geometry/Point.hpp\"\n\ntemplate<typename T, T eps = default_eps<T>, typename\
    \ MulT = T>\nstruct Point {\n    using value_type = T;\n    using mul_type = MulT;\n\
    \    static constexpr T eps_val = eps;\n\n    T x, y;\n    Point(): x(0), y(0)\
    \ {}\n    Point(T _x, T _y): x(_x), y(_y) {}\n\n    template<typename U, U _eps,\
    \ typename _MulT>\n    Point(const Point<U, _eps, _MulT> &other): x(static_cast<T>(other.x)),\
    \ y(static_cast<T>(other.y)) {}\n\n    static int sign(auto x) { return (x > eps)\
    \ - (x < -eps); }\n    static int cmp(auto x, auto y) { return sign(x - y); }\n\
    \n    friend std::ostream &operator<<(std::ostream &o, const Point &p) {\n   \
    \     return o << '(' << p.x << ',' << p.y << ')';\n    }\n\n    friend std::strong_ordering\
    \ operator<=>(const Point &a, const Point &b) {\n        if (auto res = cmp(a.x,\
    \ b.x); res != 0)\n            return res <=> 0;\n        return cmp(a.y, b.y)\
    \ <=> 0;\n    }\n    friend bool operator==(const Point &a, const Point &b) {\n\
    \        return cmp(a.x, b.x) == 0 && cmp(a.y, b.y) == 0;\n    }\n\n    Point\
    \ operator-() const { return Point(-x, -y); }\n\n    Point &operator+=(const Point\
    \ &p) {\n        x += p.x, y += p.y;\n        return *this;\n    }\n    Point\
    \ &operator-=(const Point &p) {\n        x -= p.x, y -= p.y;\n        return *this;\n\
    \    }\n    Point &operator*=(T v) {\n        x *= v, y *= v;\n        return\
    \ *this;\n    }\n    Point &operator/=(T v) {\n        x /= v, y /= v;\n     \
    \   return *this;\n    }\n\n    friend Point operator+(const Point &a, const Point\
    \ &b) { return Point(a) += b; }\n    friend Point operator-(const Point &a, const\
    \ Point &b) { return Point(a) -= b; }\n    friend Point operator*(const Point\
    \ &p, T v) { return Point(p) *= v; }\n    friend Point operator/(const Point &p,\
    \ T v) { return Point(p) /= v; }\n\n    friend MulT dot(const Point &a, const\
    \ Point &b) {\n        return MulT(a.x) * MulT(b.x) + MulT(a.y) * MulT(b.y);\n\
    \    }\n    friend MulT cross(const Point &a, const Point &b) {\n        return\
    \ MulT(a.x) * MulT(b.y) - MulT(a.y) * MulT(b.x);\n    }\n    // the one-argument\
    \ versions are the distance from the origin\n    friend MulT dist2(const Point\
    \ &p) {\n        return dot(p, p);\n    }\n    friend MulT dist2(const Point &a,\
    \ const Point &b) {\n        return dist2(a - b);\n    }\n\n    template<typename\
    \ Ret = DefaultFloat<T>>\n    friend Ret dist(const Point &a) {\n        return\
    \ std::sqrt(static_cast<Ret>(dist2(a))); \n    }\n    template<typename Ret =\
    \ DefaultFloat<T>>\n    friend Ret dist(const Point &a, const Point &b) {\n  \
    \      return dist<Ret>(a - b); \n    }\n    template<typename Ret = DefaultFloat<T>,\
    \ Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>\n    friend Point<Ret,\
    \ _eps, _MulT> normal(const Point &a) {\n        return Point<Ret, _eps, _MulT>(a)\
    \ / dist<Ret>(a);\n    }\n\n    friend MulT area(const Point &a, const Point &b,\
    \ const Point &c) {\n        return cross(b - a, c - a);\n    }\n    friend int\
    \ ori(const Point &a, const Point &b, const Point &c) {\n        return sign(area(a,\
    \ b, c));\n    }\n    friend bool collinear(const Point &a, const Point &b, const\
    \ Point &c) {\n        return ori(a, b, c) == 0;\n    }\n    friend bool parallel(const\
    \ Point &a, const Point &b) {\n        return sign(cross(a, b)) == 0;\n    }\n\
    \    friend bool same_direction(const Point &a, const Point &b) {\n        return\
    \ parallel(a, b) && sign(dot(a, b)) > 0;\n    }\n\n    friend Point rotate90(const\
    \ Point &p) {\n        return Point(-p.y, p.x);\n    }\n    friend Point rotate270(const\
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
    \ using value_type = T;\n    using mul_type = MulT;\n    // holds the product\
    \ of two cross products\n    using wide_mul_type = std::conditional_t<std::integral<T>,\
    \ WideInt<MulT>, MulT>;\n    static constexpr T eps_val = eps;\n    \n    Pt a,\
    \ b;\n    \n    Line() {}\n    Line(const Pt &_a, const Pt &_b): a(_a), b(_b)\
    \ {}\n\n    template<typename U, U _eps, typename _MulT>\n    Line(const Line<U,\
    \ _eps, _MulT> &other): a(other.a), b(other.b) {}\n\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const Line &ln) {\n        return o << ln.a << \"--\" << ln.b;\n    }\n\n\
    \    Pt direction() const {\n        return b - a;\n    }\n\n    friend bool parallel(const\
    \ Line &l1, const Line &l2) {\n        return parallel(l1.direction(), l2.direction());\n\
    \    }\n    friend bool same_direction(const Line &l1, const Line &l2) {\n   \
    \     return same_direction(l1.direction(), l2.direction());\n    }\n\n    template<typename\
    \ Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>\n\
    \    friend Point<Ret, _eps, _MulT> projection(const Pt &p, const Line &l) {\n\
    \        using RetP = Point<Ret, _eps, _MulT>;\n        auto d = l.direction();\n\
    \        return RetP(l.a) + RetP(d) * (Ret(dot(p - l.a, d)) / Ret(dist2(d)));\n\
    \    }\n    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T,\
    \ eps>, typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> reflection(const\
    \ Pt &p, const Line &l) {\n        using RetP = Point<Ret, _eps, _MulT>;\n   \
    \     return projection<Ret, _eps, _MulT>(p, l) * Ret(2) - RetP(p);\n    }\n\n\
    \    template<typename Ret = DefaultFloat<T>>\n    friend Ret point_to_line_dist(const\
    \ Pt &p, const Line &l) {\n        if (l.a == l.b) { return dist<Ret>(p, l.a);\
    \ }\n        return std::abs(Ret(cross(l.a - l.b, l.a - p))) / dist<Ret>(l.direction());\n\
    \    }\n    // squared distances are exact with the default Ret, but comparing\
    \ two of them needs O(C^6)\n    template<typename Ret = DefaultRational<T, MulT>>\n\
    \    friend Ret point_to_line_dist2(const Pt &p, const Line &l) {\n        if\
    \ (l.a == l.b) { return Ret(dist2(p, l.a)); }\n        Ret c(cross(l.direction(),\
    \ p - l.a));\n        return c * c / Ret(dist2(l.direction()));\n    }\n\n   \
    \ friend int side(const Pt &p, const Line &l) {\n        return ori(l.a, l.b,\
    \ p);\n    }\n\n    // better use integers if you don't need exact coordinate\n\
    \    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>,\
    \ typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> line_intersection(const\
    \ Line &l1, const Line &l2) {\n        using RetP = Point<Ret, _eps, _MulT>;\n\
    \        auto d1 = l1.direction(), d2 = l2.direction();\n        return RetP(l1.a)\
    \ - RetP(d1) * (Ret(cross(d2, l1.a - l2.a)) / Ret(cross(d2, d1)));\n    }\n  \
    \  // side of the intersection of l1 and l2 relative to l, without computing the\
    \ intersection\n    // l1 and l2 shouldn't be parallel, _MulT should hold the\
    \ product of two cross products\n    template<typename _MulT = wide_mul_type>\n\
    \    friend int intersection_side(const Line &l1, const Line &l2, const Line &l)\
    \ {\n        auto area_pair = [](const Line &a, const Line &b) {\n           \
    \ return std::pair(cross(a.direction(), b.a - a.a), cross(a.direction(), b.b -\
    \ a.a));\n        };\n        auto [a02x, a02y] = area_pair(l, l2);\n        auto\
    \ [a12x, a12y] = area_pair(l1, l2);\n        if (Pt::cmp(a12x, a12y) < 0) a12x\
    \ *= -1, a12y *= -1;\n        return Pt::cmp(_MulT(a02y) * _MulT(a12x), _MulT(a02x)\
    \ * _MulT(a12y));\n    }\n\n    // l <= r is not explicitly required\n    static\
    \ bool between(auto m, auto l, auto r) {\n        return Pt::cmp(l, m) == 0 ||\
    \ Pt::cmp(m, r) == 0 || (l < m) != (r < m);\n    }\n    friend bool point_on_seg(const\
    \ Pt &p, const Line &l) {\n        return side(p, l) == 0 && between(p.x, l.a.x,\
    \ l.b.x) && between(p.y, l.a.y, l.b.y);\n    }\n    friend bool point_strictly_on_seg(const\
    \ Pt &p, const Line &l) {\n        auto d = l.direction();\n        return side(p,\
    \ l) == 0 && Pt::sign(dot(p - l.a, d)) * Pt::sign(dot(p - l.b, d)) < 0;\n    }\n\
    \n    static bool overlap(auto l1, auto r1, auto l2, auto r2) {\n        if (l1\
    \ > r1) { std::swap(l1, r1); }\n        if (l2 > r2) { std::swap(l2, r2); }\n\
    \        return Pt::cmp(r1, l2) != -1 && Pt::cmp(r2, l1) != -1;\n    }\n    friend\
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
    \    template<typename Ret = DefaultRational<T, MulT>>\n    friend Ret point_to_seg_dist2(const\
    \ Pt &p, const Line &l) {\n        auto d = l.direction();\n        if (Pt::sign(dot(p\
    \ - l.a, d)) >= 0 && Pt::sign(dot(p - l.b, d)) <= 0)\n            return point_to_line_dist2<Ret>(p,\
    \ l);\n        return Ret(std::min(dist2(p, l.a), dist2(p, l.b)));\n    }\n  \
    \  template<typename Ret = DefaultFloat<T>>\n    friend Ret seg_dist(const Line\
    \ &l1, const Line &l2) {\n        if (seg_intersect(l1, l2)) { return Ret(0);\
    \ }\n        return std::min({point_to_seg_dist<Ret>(l1.a, l2), point_to_seg_dist<Ret>(l1.b,\
    \ l2),\n                    point_to_seg_dist<Ret>(l2.a, l1), point_to_seg_dist<Ret>(l2.b,\
    \ l1)});\n    }\n    // Ret should hold O(C^6) since the results are compared\n\
    \    template<typename Ret = DefaultRational<T, MulT>>\n    friend Ret seg_dist2(const\
    \ Line &l1, const Line &l2) {\n        if (seg_intersect(l1, l2)) { return Ret(0);\
    \ }\n        return std::min({point_to_seg_dist2<Ret>(l1.a, l2), point_to_seg_dist2<Ret>(l1.b,\
    \ l2),\n                    point_to_seg_dist2<Ret>(l2.a, l1), point_to_seg_dist2<Ret>(l2.b,\
    \ l1)});\n    }\n};\n\ntemplate<typename PointType>\nstruct LineType;\n\ntemplate<typename\
    \ T, T eps, typename MulT>\nstruct LineType<Point<T, eps, MulT>> {\n    using\
    \ type = Line<T, eps, MulT>;\n};\n"
  code: "#pragma once\n\n#include \"utils.hpp\"\n#include \"Point.hpp\"\n\ntemplate<typename\
    \ T, T eps = default_eps<T>, typename MulT = T>\nstruct Line {\n    using Pt =\
    \ Point<T, eps, MulT>;\n    using value_type = T;\n    using mul_type = MulT;\n\
    \    // holds the product of two cross products\n    using wide_mul_type = std::conditional_t<std::integral<T>,\
    \ WideInt<MulT>, MulT>;\n    static constexpr T eps_val = eps;\n    \n    Pt a,\
    \ b;\n    \n    Line() {}\n    Line(const Pt &_a, const Pt &_b): a(_a), b(_b)\
    \ {}\n\n    template<typename U, U _eps, typename _MulT>\n    Line(const Line<U,\
    \ _eps, _MulT> &other): a(other.a), b(other.b) {}\n\n    friend std::ostream &operator<<(std::ostream\
    \ &o, const Line &ln) {\n        return o << ln.a << \"--\" << ln.b;\n    }\n\n\
    \    Pt direction() const {\n        return b - a;\n    }\n\n    friend bool parallel(const\
    \ Line &l1, const Line &l2) {\n        return parallel(l1.direction(), l2.direction());\n\
    \    }\n    friend bool same_direction(const Line &l1, const Line &l2) {\n   \
    \     return same_direction(l1.direction(), l2.direction());\n    }\n\n    template<typename\
    \ Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>, typename _MulT = Ret>\n\
    \    friend Point<Ret, _eps, _MulT> projection(const Pt &p, const Line &l) {\n\
    \        using RetP = Point<Ret, _eps, _MulT>;\n        auto d = l.direction();\n\
    \        return RetP(l.a) + RetP(d) * (Ret(dot(p - l.a, d)) / Ret(dist2(d)));\n\
    \    }\n    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T,\
    \ eps>, typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> reflection(const\
    \ Pt &p, const Line &l) {\n        using RetP = Point<Ret, _eps, _MulT>;\n   \
    \     return projection<Ret, _eps, _MulT>(p, l) * Ret(2) - RetP(p);\n    }\n\n\
    \    template<typename Ret = DefaultFloat<T>>\n    friend Ret point_to_line_dist(const\
    \ Pt &p, const Line &l) {\n        if (l.a == l.b) { return dist<Ret>(p, l.a);\
    \ }\n        return std::abs(Ret(cross(l.a - l.b, l.a - p))) / dist<Ret>(l.direction());\n\
    \    }\n    // squared distances are exact with the default Ret, but comparing\
    \ two of them needs O(C^6)\n    template<typename Ret = DefaultRational<T, MulT>>\n\
    \    friend Ret point_to_line_dist2(const Pt &p, const Line &l) {\n        if\
    \ (l.a == l.b) { return Ret(dist2(p, l.a)); }\n        Ret c(cross(l.direction(),\
    \ p - l.a));\n        return c * c / Ret(dist2(l.direction()));\n    }\n\n   \
    \ friend int side(const Pt &p, const Line &l) {\n        return ori(l.a, l.b,\
    \ p);\n    }\n\n    // better use integers if you don't need exact coordinate\n\
    \    template<typename Ret = DefaultFloat<T>, Ret _eps = eps_for<Ret, T, eps>,\
    \ typename _MulT = Ret>\n    friend Point<Ret, _eps, _MulT> line_intersection(const\
    \ Line &l1, const Line &l2) {\n        using RetP = Point<Ret, _eps, _MulT>;\n\
    \        auto d1 = l1.direction(), d2 = l2.direction();\n        return RetP(l1.a)\
    \ - RetP(d1) * (Ret(cross(d2, l1.a - l2.a)) / Ret(cross(d2, d1)));\n    }\n  \
    \  // side of the intersection of l1 and l2 relative to l, without computing the\
    \ intersection\n    // l1 and l2 shouldn't be parallel, _MulT should hold the\
    \ product of two cross products\n    template<typename _MulT = wide_mul_type>\n\
    \    friend int intersection_side(const Line &l1, const Line &l2, const Line &l)\
    \ {\n        auto area_pair = [](const Line &a, const Line &b) {\n           \
    \ return std::pair(cross(a.direction(), b.a - a.a), cross(a.direction(), b.b -\
    \ a.a));\n        };\n        auto [a02x, a02y] = area_pair(l, l2);\n        auto\
    \ [a12x, a12y] = area_pair(l1, l2);\n        if (Pt::cmp(a12x, a12y) < 0) a12x\
    \ *= -1, a12y *= -1;\n        return Pt::cmp(_MulT(a02y) * _MulT(a12x), _MulT(a02x)\
    \ * _MulT(a12y));\n    }\n\n    // l <= r is not explicitly required\n    static\
    \ bool between(auto m, auto l, auto r) {\n        return Pt::cmp(l, m) == 0 ||\
    \ Pt::cmp(m, r) == 0 || (l < m) != (r < m);\n    }\n    friend bool point_on_seg(const\
    \ Pt &p, const Line &l) {\n        return side(p, l) == 0 && between(p.x, l.a.x,\
    \ l.b.x) && between(p.y, l.a.y, l.b.y);\n    }\n    friend bool point_strictly_on_seg(const\
    \ Pt &p, const Line &l) {\n        auto d = l.direction();\n        return side(p,\
    \ l) == 0 && Pt::sign(dot(p - l.a, d)) * Pt::sign(dot(p - l.b, d)) < 0;\n    }\n\
    \n    static bool overlap(auto l1, auto r1, auto l2, auto r2) {\n        if (l1\
    \ > r1) { std::swap(l1, r1); }\n        if (l2 > r2) { std::swap(l2, r2); }\n\
    \        return Pt::cmp(r1, l2) != -1 && Pt::cmp(r2, l1) != -1;\n    }\n    friend\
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
    \    template<typename Ret = DefaultRational<T, MulT>>\n    friend Ret point_to_seg_dist2(const\
    \ Pt &p, const Line &l) {\n        auto d = l.direction();\n        if (Pt::sign(dot(p\
    \ - l.a, d)) >= 0 && Pt::sign(dot(p - l.b, d)) <= 0)\n            return point_to_line_dist2<Ret>(p,\
    \ l);\n        return Ret(std::min(dist2(p, l.a), dist2(p, l.b)));\n    }\n  \
    \  template<typename Ret = DefaultFloat<T>>\n    friend Ret seg_dist(const Line\
    \ &l1, const Line &l2) {\n        if (seg_intersect(l1, l2)) { return Ret(0);\
    \ }\n        return std::min({point_to_seg_dist<Ret>(l1.a, l2), point_to_seg_dist<Ret>(l1.b,\
    \ l2),\n                    point_to_seg_dist<Ret>(l2.a, l1), point_to_seg_dist<Ret>(l2.b,\
    \ l1)});\n    }\n    // Ret should hold O(C^6) since the results are compared\n\
    \    template<typename Ret = DefaultRational<T, MulT>>\n    friend Ret seg_dist2(const\
    \ Line &l1, const Line &l2) {\n        if (seg_intersect(l1, l2)) { return Ret(0);\
    \ }\n        return std::min({point_to_seg_dist2<Ret>(l1.a, l2), point_to_seg_dist2<Ret>(l1.b,\
    \ l2),\n                    point_to_seg_dist2<Ret>(l2.a, l1), point_to_seg_dist2<Ret>(l2.b,\
    \ l1)});\n    }\n};\n\ntemplate<typename PointType>\nstruct LineType;\n\ntemplate<typename\
    \ T, T eps, typename MulT>\nstruct LineType<Point<T, eps, MulT>> {\n    using\
    \ type = Line<T, eps, MulT>;\n};\n"
  dependsOn:
  - Geometry/utils.hpp
  - Numeric/Fraction.hpp
  - Numeric/i128.hpp
  - Geometry/Point.hpp
  isVerificationFile: false
  path: Geometry/Line.hpp
  requiredBy:
  - Geometry/HalfPlaneIntersection.hpp
  - Geometry/Circle.hpp
  timestamp: '2026-11-25 22:29:35+08:00'
  verificationStatus: LIBRARY_ALL_AC
  verifiedWith:
  - test/aoj/CGL_7_F_tangent_to_a_circle.test.cpp
  - test/aoj/CGL_7_H_intersection_of_a_circle_and_a_polygon.test.cpp
  - test/aoj/CGL_7_A_intersection_of_circles.test.cpp
  - test/aoj/CGL_7_D_cross_points_of_a_circle_and_a_line.test.cpp
  - test/aoj/CGL_7_G_common_tangent.test.cpp
  - test/aoj/CGL_7_I_area_of_intersection_between_two_circles.test.cpp
  - test/aoj/CGL_7_E_cross_points_of_circles.test.cpp
documentation_of: Geometry/Line.hpp
layout: document
redirect_from:
- /library/Geometry/Line.hpp
- /library/Geometry/Line.hpp.html
title: Geometry/Line.hpp
---
