---
title: Linear Equation over F2
documentation_of: ../../Math/LinearEquationF2.hpp
status: stable
---

[LinearEquation](LinearEquation.hpp) over $\mathbb{F}_2$: solves $Ax = b$ for a [MatrixF2](MatrixF2.hpp) with [GaussJordanF2](GaussJordanEliminationF2.hpp). `solve_linear_equation` is an overload of the one for `Matrix<T>`.

::::struct{name="LinearSolutionF2"}

- `DynamicBitset x`: one solution, of size $m$.
- `std::vector<DynamicBitset> basis`: a basis of the solutions of $Ay = 0$, each of size $m$.

Every solution is `x` xor some subset of `basis`, so there are $2^{\texttt{basis.size()}}$ solutions.
::::

:::function[$O(n m \min(n, m) / w)$]{name="solve_linear_equation"}

```cpp
std::optional<LinearSolutionF2> solve_linear_equation(const MatrixF2 &a, const DynamicBitset &b);
```

`std::nullopt` if there is no solution. In `x`, the free variables are $0$.

- `a`: the $n \times m$ coefficient matrix; $m$ is the number of variables.
- `b`: the right-hand side, of size $n$.
:::

## Examples

### Example: lights out on a path

Pressing light `j` toggles `j - 1`, `j` and `j + 1`; find presses that turn every light on.

```cpp
int n = 4;
MatrixF2 a(n, n);
for (int j = 0; j < n; j++)
    for (int i = std::max(0, j - 1); i <= std::min(n - 1, j + 1); i++) a[i].set(j);
DynamicBitset b(n);
b.set();
auto sol = solve_linear_equation(a, b);
// sol->x == "1001": press lights 0 and 3
int ways = 1 << sol->basis.size(); // 1
```

### Example: count solutions

```cpp
MatrixF2 a(1, 3);
a[0].set();
DynamicBitset b(std::string("1"));
auto sol = solve_linear_equation(a, b); // x0 + x1 + x2 = 1
long long cnt = sol ? 1LL << sol->basis.size() : 0; // 4
```
