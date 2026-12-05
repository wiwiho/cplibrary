---
title: Linear Equation
documentation_of: ../../Math/LinearEquation.hpp
status: stable
---

Solves a system of linear equations $Ax = b$ with [Gauss-Jordan elimination](GaussJordanElimination.hpp): one solution and a basis of the solutions of $Ay = 0$.

::::struct{name="LinearSolution<T>"}

- `std::vector<T> x`: one solution, of length $m$.
- `std::vector<std::vector<T>> basis`: a basis of the solutions of $Ay = 0$ (the null space of $A$), each of length $m$.

Every solution is `x` plus a linear combination of `basis`, so the solution is unique iff `basis` is empty, and the solution space has dimension `basis.size()` $= m - \operatorname{rank}(A)$.
::::

:::function[$O(n m \min(n, m))$]{name="solve_linear_equation"}

```cpp
template<typename T>
std::optional<LinearSolution<T>> solve_linear_equation(const Matrix<T> &a, const std::vector<T> &b);
```

`std::nullopt` if there is no solution. In `x`, the free variables are $0$.

- `typename T`: a field, e.g. [ModInt](ModInt.hpp) with a prime modulus, [Fraction](Numeric/Fraction.hpp) or `double`.
- `a`: the $n \times m$ coefficient matrix; $m$ is the number of variables.
- `b`: the right-hand side, of length $n$.

> [!NOTE]
> For floating-point `T`, the default `eps` of `GaussJordan` decides which values are $0$, including whether there is a solution.

:::

## Examples

### Example: unique solution modulo a prime

```cpp
using mint = ModInt<long long, 998244353>;
Matrix<mint> a{ {1, 1}, {1, -1} };
auto sol = solve_linear_equation(a, std::vector<mint>{5, 1});
assert(sol && sol->basis.empty());
// sol->x == {3, 2}
```

### Example: no solution, or infinitely many

```cpp
using mint = ModInt<long long, 998244353>;
Matrix<mint> a{ {1, 2}, {2, 4} };
assert(!solve_linear_equation(a, std::vector<mint>{1, 3}));
auto sol = solve_linear_equation(a, std::vector<mint>{1, 2});
// sol->x == {1, 0}, sol->basis == { {-2, 1} }: x = (1 - 2t, t)
```

### Example: null space

Solve with $b = 0$; `x` is then all zeros.

```cpp
using mint = ModInt<long long, 998244353>;
Matrix<mint> a{ {1, 1, 1} };
auto basis = solve_linear_equation(a, std::vector<mint>(1))->basis; // 2 vectors
```
