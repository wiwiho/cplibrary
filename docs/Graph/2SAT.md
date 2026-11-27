---
title: 2-SAT
documentation_of: ../../Graph/2SAT.hpp
---

```cpp
struct SAT {
    SAT(int n);
    int neg(int a);
    void add_clause(int a, int b);  // a or b
    void add_imply(int a, int b);   // a implies b
    void ensure_true(int a);        // a
    bool solve();
    std::vector<bool> istrue;
};
```

* There are $n$ variables. Literal $i$ means "variable $i$ is true" and $i + n$ means "variable $i$ is false"; `neg(a)` is the negation of literal `a`.
* `solve` returns whether the formula is satisfiable; then `istrue[i]` is the value of variable $i$ (and `istrue[i + n]` its negation).
* $O(n + m)$ time

## Examples

### Example: at most one of a and b

```cpp
int n = 3;
SAT sat(n);
auto at_most_one = [&](int a, int b) { sat.add_clause(sat.neg(a), sat.neg(b)); };
at_most_one(0, 1);
sat.add_clause(1, 2);       // x1 or x2
sat.ensure_true(sat.neg(2)); // not x2
if (sat.solve()) {
    for (int i = 0; i < n; i++) std::cout << sat.istrue[i];
}
```
