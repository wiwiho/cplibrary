---
title: Gauss-Jordan Elimination
documentation_of: ../../Math/GaussJordanElimination.hpp
status: stable
---

Gauss-Jordan elimination of a [Matrix](Matrix.hpp) into reduced row echelon form, with its rank, determinant and inverse. For $Ax = b$, use [LinearEquation](LinearEquation.hpp).

::::struct{name="GaussJordan<T, eps>"}

```cpp
template<typename T, auto eps = 1e-9>
struct GaussJordan;
```

Eliminates an $n \times m$ matrix `a` in the constructor. Usually the free functions below are enough; use the struct for the RREF or the pivot columns.

- `typename T`: a field, e.g. [ModInt](ModInt.hpp) with a prime modulus, [Fraction](Numeric/Fraction.hpp) or `double`.
- `auto eps`: for floating-point `T` only, values with absolute value at most `eps` are treated as $0$. Other types compare with `T(0)` exactly.
- `int rank`: the rank of `a`.
- `T det`: the determinant of `a`; meaningful only when $n = m$.
- `Matrix<T> rref`: the reduced row echelon form of `a`. Its first `rank` rows are nonzero, with a $1$ at their pivot column and $0$ elsewhere in that column; the other rows are $0$.
- `std::vector<int> cols`: `cols[i]` is the pivot column of row `i` of `rref`, increasing, of length `rank`.
- `Matrix<T> inv`: with `compute_inv`, an $n \times n$ invertible matrix such that `inv * a == rref`, so the inverse of `a` when `a` is square and `rank` $= n$. Otherwise empty.

:::function[$O(n m \min(n, m))$]{name="GaussJordan"}

```cpp
GaussJordan(const Matrix<T> &a, bool compute_inv = false);
```

With `compute_inv`, $O(n m \min(n, m) + n^2 \min(n, m))$.

For floating-point `T`, the pivot of each column is the entry of largest absolute value (partial pivoting); otherwise it is the first nonzero one.
:::

::::

:::function[$O(n m \min(n, m))$]{name="matrix_rank"}

```cpp
template<typename T>
int matrix_rank(const Matrix<T> &a);
```
:::

:::function[$O(n^3)$]{name="matrix_det"}

```cpp
template<typename T>
T matrix_det(const Matrix<T> &a);
```

Requires `a` to be square.
:::

:::function[$O(n^3)$]{name="matrix_inverse"}

```cpp
template<typename T>
std::optional<Matrix<T>> matrix_inverse(const Matrix<T> &a);
```

`std::nullopt` if `a` is singular. Requires `a` to be square.
:::

> [!NOTE]
> The free functions use the default `eps`. For another tolerance, use `GaussJordan<double, 1e-12>(a)` directly.

## Examples

### Example: rank, determinant and inverse modulo a prime

```cpp
using mint = ModInt<long long, 998244353>;
Matrix<mint> a{ {1, 2}, {3, 4} };
int r = matrix_rank(a);   // 2
mint d = matrix_det(a);   // -2
if (auto inv = matrix_inverse(a)) {
    mint x = (*inv)[0][0]; // -2
}
```

### Example: pivot columns

The pivot columns of the RREF are the columns of a maximal linearly independent subset of the columns of `a`.

```cpp
Matrix<double> a{ {1, 2, 3}, {2, 4, 7} };
GaussJordan elim(a);
// elim.cols == {0, 2}: columns 0 and 2 form a basis of the column space
```

### Example: tolerance for floating-point

```cpp
Matrix<double> a{ {1, 1}, {1, 1 + 1e-10} };
int r1 = matrix_rank(a);                    // 1 with the default eps = 1e-9
int r2 = GaussJordan<double, 1e-12>(a).rank; // 2
```
