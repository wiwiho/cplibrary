# AGENTS.md

This is a library for competitive programming. Files are expected to be included without any manual modification, so appropriate interface design is important.

## Language and toolchain

- Use C++23. Use `g++-16` to compile.
- Note that `<bits/stdc++.h>` of `g++-16` does not provide `assert`; `<cassert>` must be included separately.

## Header files

- Header files use the `.hpp` extension and start with `#pragma once`.
- A header file may assume the file including it has `#include <cassert>` and `#include <bits/stdc++.h>`, but neither `using namespace std` nor `#include "Basic/DefaultCode.hpp"`.
- Do not rely on any other macro or alias from `Basic/DefaultCode.hpp` either (e.g. `ll`, `pii`, `iter`, `pb`, `StarBurstStream`).
- Qualify every standard library name with `std::`. Be careful with math functions such as `abs` and `sqrt`: an unqualified call may silently resolve to the C version in the global namespace (e.g. `::abs(int)` truncates `long long`).
- Include other headers of this library by a path relative to the current file (e.g. `#include "Point.hpp"`) or to the repository root (e.g. `#include "Graph/Graph.hpp"`).
- Files in `Basic/` (`DefaultCode.hpp`, `template.cpp`, `Debug.hpp`) are the contest template, not library headers, so the rules above do not apply to them.

## Design

- Prefer templates rather than inheritance.
- Clear template type requirements are good (use `requires` or concepts), but avoid unnecessary and over-complicated template metaprogramming. Use it only if it enhances readability.
- Prefer range algorithms such as `std::ranges::sort` rather than `std::sort`.
- Prefer `emplace_back` / `emplace` rather than `push_back` / `push`.
- Keep the code short and readable; it may be copied into a contest submission.

## Style

- Indent with 4 spaces.
- Types use `PascalCase`; functions and variables use `snake_case`. The only exception is `DSU::findDSU` and `DSU::unionDSU` in `DataStructure/DSU.hpp`; keep them as they are.
- Constructor parameters that would shadow a member use a leading underscore (e.g. `DSU(int _n): n(_n)`).
- Comments are in plain English and kept short, since headers are pasted into submissions. Do not describe what a function does or returns (ordering, return codes, ...): that belongs in the docs. Keep only important caveats (preconditions, degenerate cases, surprising conventions such as doubled coordinates), bound derivations, and explanations of code that is really hard to follow.

## Geometry

- Points are `Point<T, C>` (`Geometry/Point.hpp`). `T` is the coordinate type and `C` a bound on $|x|, |y|$ (a `Bound`, so `1e9` and `1'000'000'000` are the same). `Line` and `Circle` take the same parameters.
- Exact results get their type from the bound: `a - b` has bound `Pa + Pb`, `dot` and `cross` return `Fit<T, 2 * Pa * Pb>`. When a function needs more (e.g. a product of two crosses), compute the bound of every intermediate value and use `Fit<T, bound>`; `Fit` fails with a `static_assert` beyond `__int128` unless `GEOMETRY_NO_RANGE_CHECK` is defined. Write a short comment with the derivation when it is not obvious.
- Functions are free function templates whose arguments may have different types. Take each point as its own `GeoPoint` parameter (operations on mixed points widen the type and bound by themselves). Take lines and circles as `GeoLine` / `GeoCircle` parameters, and when there are several of them, or the analysis of a bound needs one `C`, start with `auto [x, y] = as_common<F>(...)` and a leading `typename F = void` parameter, so that `f<double>(...)` computes in `double`. Functions with a non-exact result use `F` as the floating-point type of the result instead, as `using R = FloatOr<F, CommonValue<...>>` (e.g. returning `Point<R>`), and compute exactly before converting to `R` where they can.
- Operations that keep a type (`+=`, `-=`, `*=`, `/=`, and `p * v`, `p / v` with integer results) do not check the bound, like `short` in C++; everything else that returns a new value widens it.
- Compare with `sgn(x)` and `sgn(x, y)` (`Geometry/utils.hpp`) instead of raw comparisons: they use the global tolerance `geo_eps<F>` for floating-point values and are exact otherwise.
- Prefer integer coordinates when exact results are not needed.
- Polygons are `std::vector<Point<T, C>>`; a query point or line may be of another type. Convex polygons are counterclockwise without collinear vertices, as `get_convex_hull` returns them. Functions that find vertices or points of a set return indices (`get_convex_hull`, `convex_extreme`, `convex_tangents`); `vw::index_into` and `vw::to_vector` (`Misc/Views.hpp`) turn them into points.
- Naming and return values: `seg_` / `ray_` / `line_` say how a `Line` is read; `..._dist2` is an exact squared distance (a `Ratio` for integers) and `..._dist` a floating-point one; position tests such as `point_to_circle`, `point_to_polygon` return `-1` inside, `0` on the boundary, `1` outside; `side` and `ori` return `1` for left (counterclockwise). A strict variant is `..._strictly_...` (`seg_strictly_intersect`) or a `bool strict` parameter, and excludes touching at endpoints or boundaries.
- State degenerate preconditions (e.g. `l.a != l.b`, collinear input, identical circles) in a comment and in the docs rather than handling them silently.
- Test each new function against a brute force in a self check (exact parametric checks with `__int128` work well), and add a case with mixed point / line / circle types to `test/self_check/geometry_mixed_types.test.cpp` when it takes several objects.

## Tests

- Tests are verified with [online-judge-verify-helper](https://github.com/online-judge-tools/verification-helper): `oj-verify run <files>`. The compiler and flags are set in `.verify-helper/config.toml`.
- Library Checker tests live in `test/library_checker/<category>/<problem>.test.cpp`, where `<category>` and `<problem>` follow the directory names of [library-checker-problems](https://github.com/yosupo06/library-checker-problems) (e.g. `geo/static_convex_hull`).
- AOJ tests live in `test/aoj/<problem id>_<problem name>.test.cpp` (e.g. `test/aoj/CGL_7_A_intersection_of_circles.test.cpp`). Add `#define ERROR <tolerance>` for problems with floating-point output.
- Tests for judges that oj-verify cannot run (e.g. CSES) live in `test/<judge>/` and add `#define IGNORE`.
- Tests with no suitable judge problem check the library against a brute force or another header by themselves. They live in `test/self_check/<name>.test.cpp`, have `#define IGNORE` and no `PROBLEM`, read no input, and fail by `assert` (compile with the flags in `.verify-helper/config.toml` and run).
- `IGNORE` tests are recorded in `.verify-helper/timestamps.remote.json` by hand after they pass: commit the test and the library first, then add `"<test path>": "<time>"`, where `<time>` is the output of `git log -1 --date=iso --pretty=%ad -- <test> <headers it includes>` (the same rule as oj-verify and cplib-web). Commit it with `chore: record manual verification of ...`.
- Each test starts with `#define PROBLEM "<url>"`, then the library headers are included.
- Every test must `#include <cassert>` and `#include <bits/stdc++.h>` (in this order, before the library headers), even if it does not use `assert` itself.
- Tests must not use `using namespace std` and must not include `Basic/DefaultCode.hpp`.

## Documentation

- Every library header has a page at `docs/<directory>/<File>.md` (e.g. `docs/Graph/RootedTree.md` for `Graph/RootedTree.hpp`). Write or update it together with the header.
- The page starts with front matter, which attaches it to the header:
  ```
  ---
  title: Rooted Tree
  documentation_of: ../../Graph/RootedTree.hpp
  ---
  ```
  Leave out `status:`; it defaults to `draft`, and only the user marks a page `stable`.
- Pages are rendered by [cplib-web](https://github.com/wiwiho/cplib-web), which adds directives to Markdown; its README describes the syntax. `docs/DataStructure/SegmentTree.md` is the reference page, and `docs/DataStructure/Discretizer.md` a short one.
- Contents, in English and in this order:
  1. One or two sentences on what the header provides.
  2. An API block for each public struct, class, function, concept or type, e.g. `::::struct{name="Dinic<Cap>"}` with a nested `:::function[$O(V^2 E)$]{name="max_flow"}` for each member function (or group of related ones, e.g. `name="get, set"`). The label holds the complexity. Each block has the signatures in a `cpp` block, a short description, and pitfalls (e.g. which references must outlive the object, what happens on negative cycles).
  3. Members, template parameters and function parameters as a list of items that start with code, e.g. ``- `Comp comp`: the comparator.``, which is rendered as a table. Use `` `typename T` `` for a template parameter.
  4. `> [!NOTE]`, `> [!TIP]` or `> [!WARNING]` callouts for things that must not be missed. Leave a blank line between a callout and a closing `:::`.
  5. `## Examples` with `### Example: <situation>` sections for common use cases (e.g. 1-indexed input, path queries with a BIT, restoring the answer). Each example is a `cpp` block of statements that can be pasted into `main`, with no `#include` or `main` around it.
- Each API block links to its definition, guessed from `name`. Build cplib-web against this repository (`CODEBOOK_DIR=... npm run build` there) and check the links; when one is wrong, fix it with `pattern="..."` or `line="..."`.
- Every example must compile against the current headers; check them after changing an interface.
- Link to another file by its header path: `[ShortestPaths](ShortestPaths.hpp)` relative to the current header, or `[Dinic](Flow/Dinic.hpp)` from the root.
- Do not put benchmark numbers in pages.

## Git

- Commit messages follow Conventional Commits (e.g. `feat: ...`, `refactor: ...`, `test: ...`, `chore: ...`).
