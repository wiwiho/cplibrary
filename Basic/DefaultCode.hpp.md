---
data:
  _extendedDependsOn: []
  _extendedRequiredBy: []
  _extendedVerifiedWith: []
  _isVerificationFailed: false
  _pathExtension: hpp
  _verificationStatusIcon: ':warning:'
  attributes:
    links: []
  bundledCode: "#line 1 \"Basic/DefaultCode.hpp\"\n#include <cassert>\n#include <bits/stdc++.h>\n\
    using namespace std;\n\n#define StarBurstStream ios_base::sync_with_stdio(false);\
    \ cin.tie(0);\n#define iter(a) a.begin(), a.end()\n#define pb emplace_back\n\n\
    using ll = long long;\nusing pii = pair<int, int>;\nusing pll = pair<ll, ll>;\n\
    \nvoid print_range(ranges::range auto &&r, char sep=' ', char end='\\n') {\n \
    \   bool first = true;\n    for (auto i : r) {\n        if (!first && sep) cout\
    \ << sep;\n        first = false;\n        cout << i;\n    }\n    if (end) cout\
    \ << end;\n}\n"
  code: "#include <cassert>\n#include <bits/stdc++.h>\nusing namespace std;\n\n#define\
    \ StarBurstStream ios_base::sync_with_stdio(false); cin.tie(0);\n#define iter(a)\
    \ a.begin(), a.end()\n#define pb emplace_back\n\nusing ll = long long;\nusing\
    \ pii = pair<int, int>;\nusing pll = pair<ll, ll>;\n\nvoid print_range(ranges::range\
    \ auto &&r, char sep=' ', char end='\\n') {\n    bool first = true;\n    for (auto\
    \ i : r) {\n        if (!first && sep) cout << sep;\n        first = false;\n\
    \        cout << i;\n    }\n    if (end) cout << end;\n}\n"
  dependsOn: []
  isVerificationFile: false
  path: Basic/DefaultCode.hpp
  requiredBy: []
  timestamp: '2026-10-14 23:00:23+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Basic/DefaultCode.hpp
layout: document
redirect_from:
- /library/Basic/DefaultCode.hpp
- /library/Basic/DefaultCode.hpp.html
title: Basic/DefaultCode.hpp
---
