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
- Include other headers of this library by a path relative to the current file (e.g. `#include "Point.hpp"`) or to the repository root (e.g. `#include "Basic/Type.hpp"`).
- Files in `Basic/` (`DefaultCode.hpp`, `template.cpp`, `Debug.hpp`) are the contest template, not library headers, so the rules above do not apply to them.

## Design

- Prefer templates rather than inheritance.
- Clear template type requirements are good (use `requires` or concepts), but avoid unnecessary and over-complicated template metaprogramming. Use it only if it enhances readability.
- Prefer range algorithms such as `std::ranges::sort` rather than `std::sort`.
- Keep the code short and readable; it may be copied into a contest submission.

## Style

- Indent with 4 spaces.
- Types use `PascalCase`; functions and variables use `snake_case`. The only exception is `DSU::findDSU` and `DSU::unionDSU` in `DataStructure/DSU.hpp`; keep them as they are.
- Constructor parameters that would shadow a member use a leading underscore (e.g. `DSU(int _n): n(_n)`).
- Comments are in plain English and kept short. Add one only when the behavior is not obvious from the code (e.g. ordering of the output, edge cases, preconditions).

## Geometry

- Points are `Point<T, eps, MulT>` (`Geometry/Point.hpp`). `T` is the coordinate type, `eps` the tolerance, and `MulT` the type of products such as `dot` and `cross` (e.g. `Point<int, 0, long long>`).
- Compare with `Pt::sign` and `Pt::cmp` instead of raw comparisons, so that `eps` is respected.
- Functions that produce non-exact results take a `Ret` template parameter (default `DefaultFloat<T>`). Use `eps_for<Ret, T, eps>` to choose the eps of the returned point type.
- Prefer integer coordinates when exact results are not needed.
- Geometry templates must also work with `Fraction` (`Numeric/Fraction.hpp`) as `T`. It only converts to floating-point types explicitly, so write `Ret(x)` instead of relying on an implicit conversion (e.g. `Ret r(c.r);`, not `Ret r = c.r;`), and convert to `Ret` before calling math functions such as `std::abs`.

## Tests

- Tests are verified with [online-judge-verify-helper](https://github.com/online-judge-tools/verification-helper): `oj-verify run <files>`. The compiler and flags are set in `.verify-helper/config.toml`.
- Library Checker tests live in `test/library_checker/<category>/<problem>.test.cpp`, where `<category>` and `<problem>` follow the directory names of [library-checker-problems](https://github.com/yosupo06/library-checker-problems) (e.g. `geo/static_convex_hull`).
- AOJ tests live in `test/aoj/<problem id>_<problem name>.test.cpp` (e.g. `test/aoj/CGL_7_A_intersection_of_circles.test.cpp`). Add `#define ERROR <tolerance>` for problems with floating-point output.
- Tests for judges that oj-verify cannot run (e.g. CSES) live in `test/<judge>/` and add `#define IGNORE`.
- Each test starts with `#define PROBLEM "<url>"`, then the library headers are included.
- Every test must `#include <cassert>` and `#include <bits/stdc++.h>` (in this order, before the library headers), even if it does not use `assert` itself.
- Tests must not use `using namespace std` and must not include `Basic/DefaultCode.hpp`.

## Documentation

- Every library header has a page at `docs/<directory>/<File>.md` (e.g. `docs/Graph/RootedTree.md` for `Graph/RootedTree.hpp`). Write or update it together with the header.
- The page starts with front matter, which `oj-verify docs` uses to attach it to the header:
  ```
  ---
  title: Rooted Tree
  documentation_of: ../../Graph/RootedTree.hpp
  ---
  ```
- Contents, in English and in this order:
  1. One or two sentences on what the header provides.
  2. The main signatures in a `cpp` block, followed by bullets for complexity, preconditions and pitfalls (e.g. which references must outlive the object, what happens on negative cycles).
  3. `## Members`: a table of the members and what they do, for structs with more than a couple of members.
  4. `## Examples` with `### Example: <situation>` sections for common use cases (e.g. 1-indexed input, path queries with a BIT, restoring the answer). Each example is a `cpp` block of statements that can be pasted into `main`, with no `#include` or `main` around it.
- Every example must compile against the current headers; check them after changing an interface.
- Never write `{` immediately followed by `{` or `%` in a page, including code, nor in this file (it is also published): Jekyll treats them as Liquid tags and the build fails. Put a space between them, e.g. `{ {0, 1}, {2, 3} }`.
- In math, write `\lvert x \rvert` instead of `|x|` (e.g. `$O(\lvert s \rvert)$`): kramdown treats `|` as a table separator and breaks the line.
- Link to another page by its generated name: `[ShortestPaths](ShortestPaths.hpp.html)` in the same directory, `[Dinic](../Flow/Dinic.hpp.html)` otherwise.
- Do not put benchmark numbers in pages.

## Git

- Commit messages follow Conventional Commits (e.g. `feat: ...`, `refactor: ...`, `test: ...`, `chore: ...`).
