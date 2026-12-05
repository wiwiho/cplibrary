---
title: Gauss-Jordan Elimination over F2
documentation_of: ../../Math/GaussJordanEliminationF2.hpp
status: stable
---

[GaussJordan](GaussJordanElimination.hpp) for a [MatrixF2](MatrixF2.hpp): the reduced row echelon form, rank, determinant and inverse over $\mathbb{F}_2$, with row operations on bitsets. The free functions are overloads of those for `Matrix<T>`, so both headers can be included together. For $Ax = b$, use [LinearEquationF2](LinearEquationF2.hpp).

::::struct{name="GaussJordanF2"}

The members are those of `GaussJordan<T>` with `T = bool`:

- `int rank`: the rank of `a`.
- `bool det`: the determinant of `a`, i.e. whether `rank` $= n$; meaningful only when $n = m$.
- `MatrixF2 rref`: the reduced row echelon form of `a`.
- `std::vector<int> cols`: `cols[i]` is the pivot column of row `i` of `rref`, increasing, of length `rank`.
- `MatrixF2 inv`: with `compute_inv`, an invertible $n \times n$ matrix such that `inv * a == rref`, so the inverse of `a` when `a` is square and `rank` $= n$. Otherwise empty.

:::function[$O(n m \min(n, m) / w)$]{name="GaussJordanF2"}

```cpp
GaussJordanF2(const MatrixF2 &a, bool compute_inv = false);
```

With `compute_inv`, $O((n + m) n \min(n, m) / w)$.
:::

::::

:::function[$O(n m \min(n, m) / w)$]{name="matrix_rank"}

```cpp
int matrix_rank(const MatrixF2 &a);
```

> [!TIP]
> The memory is $n$ bitsets of $m$ bits. When $n \gg m$, e.g. $n = 2^{24}$ and $m = 1$, store the transpose instead; the rank is the same.

:::

:::function[$O(n^3 / w)$]{name="matrix_det"}

```cpp
bool matrix_det(const MatrixF2 &a);
```

Requires `a` to be square.
:::

:::function[$O(n^3 / w)$]{name="matrix_inverse"}

```cpp
std::optional<MatrixF2> matrix_inverse(const MatrixF2 &a);
```

`std::nullopt` if `a` is singular. Requires `a` to be square.
:::

## Examples

### Example: rank, determinant and inverse

```cpp
MatrixF2 a(3, 3);
a[0] = DynamicBitset(std::string("110"));
a[1] = DynamicBitset(std::string("011"));
a[2] = DynamicBitset(std::string("101"));
int r = matrix_rank(a);   // 2: row 2 = row 0 + row 1
bool d = matrix_det(a);   // false
bool inv = matrix_inverse(a).has_value(); // false
```

### Example: xor basis

The first `rank` rows of `rref` form a basis of the span of the rows.

```cpp
std::vector<std::uint64_t> v{0b0110, 0b1100, 0b1010};
MatrixF2 a(v.size(), 4);
for (int i = 0; i < std::ssize(v); i++)
    for (int j = 0; j < 4; j++) a[i][j] = v[i] >> j & 1;
GaussJordanF2 elim(a);
int dim = elim.rank;              // 2
long long distinct_xors = 1LL << dim; // 4 values: subsets of v
```
