---
data:
  _extendedDependsOn: []
  _extendedRequiredBy:
  - icon: ':heavy_check_mark:'
    path: Geometry/Centers.hpp
    title: Geometry/Centers.hpp
  - icon: ':heavy_check_mark:'
    path: Geometry/Circle.hpp
    title: Geometry/Circle.hpp
  - icon: ':question:'
    path: Geometry/ConvexHull.hpp
    title: Geometry/ConvexHull.hpp
  - icon: ':warning:'
    path: Geometry/HalfPlaneIntersection.hpp
    title: Geometry/HalfPlaneIntersection.hpp
  - icon: ':heavy_check_mark:'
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
    path: test/aoj/CGL_7_A_intersection_of_circles.test.cpp
    title: test/aoj/CGL_7_A_intersection_of_circles.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_B_incircle_of_a_triangle.test.cpp
    title: test/aoj/CGL_7_B_incircle_of_a_triangle.test.cpp
  - icon: ':heavy_check_mark:'
    path: test/aoj/CGL_7_C_circumscribed_circle_of_a_triangle.test.cpp
    title: test/aoj/CGL_7_C_circumscribed_circle_of_a_triangle.test.cpp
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
    \ T, T eps>\ninline constexpr Ret eps_for = std::is_same_v<T, Ret> ? eps : default_eps<Ret>;\n\
    \n// integer type twice as wide as T, at most __int128\ntemplate<typename T>\n\
    using WideInt = std::conditional_t<(sizeof(T) <= 4), long long, __int128>;\n"
  code: "#pragma once\n\ntemplate <typename T>\nusing DefaultFloat = std::conditional_t<std::is_floating_point_v<T>,\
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
    \ long, __int128>;\n"
  dependsOn: []
  isVerificationFile: false
  path: Geometry/utils.hpp
  requiredBy:
  - Geometry/Point.hpp
  - Geometry/Centers.hpp
  - Geometry/HalfPlaneIntersection.hpp
  - Geometry/Circle.hpp
  - Geometry/PolarAngle.hpp
  - Geometry/ConvexHull.hpp
  - Geometry/Line.hpp
  timestamp: '2026-10-17 20:59:26+08:00'
  verificationStatus: LIBRARY_SOME_WA
  verifiedWith:
  - test/library_checker/geo/static_convex_hull.test.cpp
  - test/library_checker/geo/sort_points_by_argument.test.cpp
  - test/aoj/CGL_7_I_area_of_intersection_between_two_circles.test.cpp
  - test/aoj/CGL_7_G_common_tangent.test.cpp
  - test/aoj/CGL_7_E_cross_points_of_circles.test.cpp
  - test/aoj/CGL_7_A_intersection_of_circles.test.cpp
  - test/aoj/CGL_7_B_incircle_of_a_triangle.test.cpp
  - test/aoj/CGL_7_F_tangent_to_a_circle.test.cpp
  - test/aoj/CGL_7_H_intersection_of_a_circle_and_a_polygon.test.cpp
  - test/aoj/CGL_7_D_cross_points_of_a_circle_and_a_line.test.cpp
  - test/aoj/CGL_7_C_circumscribed_circle_of_a_triangle.test.cpp
  - test/CSES/2196_convex_hull.test.cpp
documentation_of: Geometry/utils.hpp
layout: document
redirect_from:
- /library/Geometry/utils.hpp
- /library/Geometry/utils.hpp.html
title: Geometry/utils.hpp
---
