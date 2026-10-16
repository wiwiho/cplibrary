---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: cpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"Basic/template.cpp\"\n#include <cassert>\n#include <bits/stdc++.h>\n\
    using namespace std;\n\n#define StarBurstStream ios_base::sync_with_stdio(false);\
    \ cin.tie(0);\n#define iter(a) a.begin(), a.end()\n#define pb emplace_back\n\n\
    using ll = long long;\nusing pii = pair<int, int>;\nusing pll = pair<ll, ll>;\n\
    \nvoid print_range(ranges::range auto &&r, char sep=' ', char end='\\n') {\n \
    \   bool first = true;\n    for (auto i : r) {\n        if (!first && sep) cout\
    \ << sep;\n        first = false;\n        cout << i;\n    }\n    if (end) cout\
    \ << end;\n}\n\n#ifdef zisk\nvoid debug() { cerr << \"\\e[0m\\n\"; }\ntemplate<typename\
    \ T>\nconcept TupleLike = requires(T x) { get<0>(x); };\ntemplate<typename T>\n\
    void _debug(T&& x) {\n    if constexpr (ranges::range<T> && \n            !is_convertible_v<T,\
    \ string_view>) {\n        cerr << \"{ \"; for (auto&& i : x) _debug(i); \n  \
    \      cerr << \"} \"; \n    } else if constexpr (TupleLike<T>) {\n        cerr\
    \ << \"( \";\n        apply([](auto&&... a){ (_debug(a), ...); }, x);\n      \
    \  cerr << \") \";\n    } else cerr << x << \" \";\n}\nvoid _debug_color(int color)\
    \ { cerr << \"\\e[1;\" << color << \"m\"; }\nvoid _debug_many(auto&&... a) { (_debug(a),\
    \ ...); }\nvoid debug(auto&&... a) { \n    _debug_color(33);\n    _debug_many(a...);\n\
    \    debug();\n}\n#define safe debug(__PRETTY_FUNCTION__, __LINE__, \"safe\")\n\
    #define debug_name(a...) debug(string(#a), \"=\", a)\n#else\n#define safe void()\n\
    #define debug(...) void()\n#define debug_name(...) void()\n#endif\n\nint main()\
    \ {\n    StarBurstStream;\n\n}\n"
  code: "#include <cassert>\n#include <bits/stdc++.h>\nusing namespace std;\n\n#define\
    \ StarBurstStream ios_base::sync_with_stdio(false); cin.tie(0);\n#define iter(a)\
    \ a.begin(), a.end()\n#define pb emplace_back\n\nusing ll = long long;\nusing\
    \ pii = pair<int, int>;\nusing pll = pair<ll, ll>;\n\nvoid print_range(ranges::range\
    \ auto &&r, char sep=' ', char end='\\n') {\n    bool first = true;\n    for (auto\
    \ i : r) {\n        if (!first && sep) cout << sep;\n        first = false;\n\
    \        cout << i;\n    }\n    if (end) cout << end;\n}\n\n#ifdef zisk\nvoid\
    \ debug() { cerr << \"\\e[0m\\n\"; }\ntemplate<typename T>\nconcept TupleLike\
    \ = requires(T x) { get<0>(x); };\ntemplate<typename T>\nvoid _debug(T&& x) {\n\
    \    if constexpr (ranges::range<T> && \n            !is_convertible_v<T, string_view>)\
    \ {\n        cerr << \"{ \"; for (auto&& i : x) _debug(i); \n        cerr << \"\
    } \"; \n    } else if constexpr (TupleLike<T>) {\n        cerr << \"( \";\n  \
    \      apply([](auto&&... a){ (_debug(a), ...); }, x);\n        cerr << \") \"\
    ;\n    } else cerr << x << \" \";\n}\nvoid _debug_color(int color) { cerr << \"\
    \\e[1;\" << color << \"m\"; }\nvoid _debug_many(auto&&... a) { (_debug(a), ...);\
    \ }\nvoid debug(auto&&... a) { \n    _debug_color(33);\n    _debug_many(a...);\n\
    \    debug();\n}\n#define safe debug(__PRETTY_FUNCTION__, __LINE__, \"safe\")\n\
    #define debug_name(a...) debug(string(#a), \"=\", a)\n#else\n#define safe void()\n\
    #define debug(...) void()\n#define debug_name(...) void()\n#endif\n\nint main()\
    \ {\n    StarBurstStream;\n\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Basic/template.cpp
  requiredBy: []
  timestamp: '2026-10-14 23:00:23+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Basic/template.cpp
layout: document
redirect_from:
- /library/Basic/template.cpp
- /library/Basic/template.cpp.html
title: Basic/template.cpp
---
