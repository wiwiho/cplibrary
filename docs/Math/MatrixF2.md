---
title: Matrix over F2
documentation_of: ../../Math/MatrixF2.hpp
status: stable
---

A matrix over $\mathbb{F}_2$ whose rows are [DynamicBitset](DataStructure/DynamicBitset.hpp)s, so row operations take $O(m / w)$. It mirrors [Matrix](Matrix.hpp); for elimination use [GaussJordanEliminationF2](GaussJordanEliminationF2.hpp).

::::struct{name="MatrixF2"}

- `int n, m`: the numbers of rows and columns.
- `std::vector<DynamicBitset> mat`: the rows, each of size `m`.

:::function[$O(n m / w)$]{name="MatrixF2"}

```cpp
MatrixF2(int n = 0, int m = 0);
static MatrixF2 identity(int k);
```

The zero $n \times m$ matrix, or the $k \times k$ identity.
:::

:::function[$O(1)$]{name="operator[]" pattern="DynamicBitset &operator\[\]"}

```cpp
DynamicBitset &operator[](int i);
const DynamicBitset &operator[](int i) const;
```

Row `i`, so `a[i][j]` is the entry and `a[i] ^= a[k]` adds rows.

> [!WARNING]
> Keep every row of size `m`: assigning a row of another size (e.g. reading a string of the wrong length) is not checked here, only later by the `assert` in `^=`.

:::

:::function[$O(n m / w)$]{name="operator+" pattern="operator\+="}

```cpp
MatrixF2 &operator+=(const MatrixF2 &rhs);
MatrixF2 operator+(MatrixF2 lhs, const MatrixF2 &rhs);
```

Entry-wise xor; subtraction is the same.
:::

:::function[$O(n m k / w)$]{name="operator*" pattern="operator\*"}

```cpp
MatrixF2 operator*(const MatrixF2 &lhs, const MatrixF2 &rhs);
```

$n \times m$ times $m \times k$. Row `i` of the result is the xor of the rows `k` of `rhs` with `lhs[i][k]` set, so sparse `lhs` is faster.
:::

:::function[$O(n m)$]{name="transpose"}

```cpp
MatrixF2 transpose() const;
```
:::

:::function[$O(n m / w)$]{name="operator==" pattern="operator=="}

```cpp
friend bool operator==(const MatrixF2 &, const MatrixF2 &);
```
:::

::::

## Examples

### Example: read a matrix

Rows are [DynamicBitset](DataStructure/DynamicBitset.hpp)s, whose strings put the highest bit first like `std::bitset`. When `s[j]` is column `j`, set the bits one by one:

```cpp
int n = 2, m = 3;
std::istringstream in("110\n011");
MatrixF2 a(n, m);
for (int i = 0; i < n; i++) {
    std::string s;
    in >> s;
    for (int j = 0; j < m; j++) a[i][j] = s[j] == '1';
}
// a[0][0] = a[0][1] = 1
```

### Example: power with fast_pow

```cpp
MatrixF2 a(2, 2);
a[0].set(1), a[1].set(0), a[1].set(1);
MatrixF2 p = fast_pow(a, 1'000'000'000'000LL, std::multiplies<>(), MatrixF2::identity(2));
```
