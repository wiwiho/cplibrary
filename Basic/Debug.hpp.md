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
  bundledCode: "#line 1 \"Basic/Debug.hpp\"\n#ifdef zisk\nvoid debug() { cerr << \"\
    \\e[0m\\n\"; }\ntemplate<typename T>\nconcept TupleLike = requires(T x) { get<0>(x);\
    \ };\ntemplate<typename T>\nvoid _debug(T&& x) {\n    if constexpr (ranges::range<T>\
    \ && \n            !is_convertible_v<T, string_view>) {\n        cerr << \"{ \"\
    ; for (auto&& i : x) _debug(i); \n        cerr << \"} \"; \n    } else if constexpr\
    \ (TupleLike<T>) {\n        cerr << \"( \";\n        apply([](auto&&... a){ (_debug(a),\
    \ ...); }, x);\n        cerr << \") \";\n    } else cerr << x << \" \";\n}\nvoid\
    \ _debug_color(int color) { cerr << \"\\e[1;\" << color << \"m\"; }\nvoid _debug_many(auto&&...\
    \ a) { (_debug(a), ...); }\nvoid debug(auto&&... a) { \n    _debug_color(33);\n\
    \    _debug_many(a...);\n    debug();\n}\n#define safe debug(__PRETTY_FUNCTION__,\
    \ __LINE__, \"safe\")\n#define debug_name(a...) debug(string(#a), \"=\", a)\n\
    #else\n#define safe void()\n#define debug(...) void()\n#define debug_name(...)\
    \ void()\n#endif\n"
  code: "#ifdef zisk\nvoid debug() { cerr << \"\\e[0m\\n\"; }\ntemplate<typename T>\n\
    concept TupleLike = requires(T x) { get<0>(x); };\ntemplate<typename T>\nvoid\
    \ _debug(T&& x) {\n    if constexpr (ranges::range<T> && \n            !is_convertible_v<T,\
    \ string_view>) {\n        cerr << \"{ \"; for (auto&& i : x) _debug(i); \n  \
    \      cerr << \"} \"; \n    } else if constexpr (TupleLike<T>) {\n        cerr\
    \ << \"( \";\n        apply([](auto&&... a){ (_debug(a), ...); }, x);\n      \
    \  cerr << \") \";\n    } else cerr << x << \" \";\n}\nvoid _debug_color(int color)\
    \ { cerr << \"\\e[1;\" << color << \"m\"; }\nvoid _debug_many(auto&&... a) { (_debug(a),\
    \ ...); }\nvoid debug(auto&&... a) { \n    _debug_color(33);\n    _debug_many(a...);\n\
    \    debug();\n}\n#define safe debug(__PRETTY_FUNCTION__, __LINE__, \"safe\")\n\
    #define debug_name(a...) debug(string(#a), \"=\", a)\n#else\n#define safe void()\n\
    #define debug(...) void()\n#define debug_name(...) void()\n#endif\n"
  dependsOn: []
  isVerificationFile: false
  path: Basic/Debug.hpp
  requiredBy: []
  timestamp: '2026-10-14 23:00:23+08:00'
  verificationStatus: LIBRARY_NO_TESTS
  verifiedWith: []
documentation_of: Basic/Debug.hpp
layout: document
redirect_from:
- /library/Basic/Debug.hpp
- /library/Basic/Debug.hpp.html
title: Basic/Debug.hpp
---
