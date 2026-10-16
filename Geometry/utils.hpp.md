---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':question:'
    path: Geometry/ConvexHull.hpp
    title: Geometry/ConvexHull.hpp
  - icon: ':warning:'
    path: Geometry/Line.hpp
    title: Geometry/Line.hpp
  - icon: ':question:'
    path: Geometry/Point.hpp
    title: Geometry/Point.hpp
  - icon: ':warning:'
    path: Geometry/PolarAngle.hpp
    title: Geometry/PolarAngle.hpp
  _extendedVerifiedWith:
  - icon: ':x:'
    path: test/CSES/2196_convex_hull.test.cpp
    title: test/CSES/2196_convex_hull.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/geo/sort_points_by_argument.test.cpp
    title: test/library_checker/geo/sort_points_by_argument.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/library_checker/geo/static_convex_hull.test.cpp
    title: test/library_checker/geo/static_convex_hull.test.cpp
  _isVerificationFailed: true
  _pathExtension: hpp
  _verificationStatusIcon: ':question:'
  attributes:
    links: []
  bundledCode: "#line 2 \"Geometry/utils.hpp\"\n\ntemplate <typename T>\nusing DefaultFloat\
    \ = std::conditional_t<std::is_floating_point_v<T>, T, double>;\n\ntemplate<typename\
    \ T>\ninline constexpr T default_eps = []() {\n    if constexpr (std::integral<T>)\n\
    \        return T(0);\n    else if constexpr (std::is_same_v<T, float>)\n    \
    \    return T(1e-6);\n    else if constexpr (std::is_same_v<T, double>)\n    \
    \    return T(1e-9);\n    else if constexpr (std::is_same_v<T, long double>)\n\
    \        return T(1e-12);\n    else {\n        static_assert(false, \"Default\
    \ eps not available for this type.\");\n        return T{};\n    }\n}();\n\n//\
    \ eps for Ret, reuse eps if Ret is the same as T\ntemplate<typename Ret, typename\
    \ T, T eps>\ninline constexpr Ret eps_for = std::is_same_v<T, Ret> ? eps : default_eps<Ret>;\n"
  code: "#pragma once\n\ntemplate <typename T>\nusing DefaultFloat = std::conditional_t<std::is_floating_point_v<T>,\
    \ T, double>;\n\ntemplate<typename T>\ninline constexpr T default_eps = []() {\n\
    \    if constexpr (std::integral<T>)\n        return T(0);\n    else if constexpr\
    \ (std::is_same_v<T, float>)\n        return T(1e-6);\n    else if constexpr (std::is_same_v<T,\
    \ double>)\n        return T(1e-9);\n    else if constexpr (std::is_same_v<T,\
    \ long double>)\n        return T(1e-12);\n    else {\n        static_assert(false,\
    \ \"Default eps not available for this type.\");\n        return T{};\n    }\n\
    }();\n\n// eps for Ret, reuse eps if Ret is the same as T\ntemplate<typename Ret,\
    \ typename T, T eps>\ninline constexpr Ret eps_for = std::is_same_v<T, Ret> ?\
    \ eps : default_eps<Ret>;\n"
  dependsOn: []
  isVerificationFile: false
  path: Geometry/utils.hpp
  requiredBy:
  - Geometry/Point.hpp
  - Geometry/PolarAngle.hpp
  - Geometry/ConvexHull.hpp
  - Geometry/Line.hpp
  timestamp: '2026-10-17 00:36:21+08:00'
  verificationStatus: LIBRARY_SOME_WA
  verifiedWith:
  - test/library_checker/geo/static_convex_hull.test.cpp
  - test/library_checker/geo/sort_points_by_argument.test.cpp
  - test/CSES/2196_convex_hull.test.cpp
documentation_of: Geometry/utils.hpp
layout: document
redirect_from:
- /library/Geometry/utils.hpp
- /library/Geometry/utils.hpp.html
title: Geometry/utils.hpp
---
