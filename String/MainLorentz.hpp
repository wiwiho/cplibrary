#pragma once

#include "ZFunction.hpp"

// for every p in [l, r]: s[p, p + len) = s[p + len, p + 2 len)
struct TandemRepeats {
    int l, r, len;
};

// every tandem repeat is in exactly one group, O(n log n) groups
std::vector<TandemRepeats> main_lorentz(const auto &s) {
    using T = std::ranges::range_value_t<decltype(s)>;
    std::vector<T> a(std::ranges::begin(s), std::ranges::end(s));
    std::vector<TandemRepeats> res;
    // lcp of p and t[i, |t|) for each i, 0 for i = |t|
    auto lcp_with = [](const std::vector<T> &p, const std::vector<T> &t) {
        std::vector<T> u = p;
        u.insert(u.end(), t.begin(), t.end());
        auto z = z_function(u);
        std::vector<int> r(t.size() + 1);
        for (int i = 0; i < std::ssize(t); i++) r[i] = std::min<int>(z[p.size() + i], p.size());
        return r;
    };
    auto at = [](const std::vector<int> &z, int i) { return i < std::ssize(z) ? z[i] : 0; };
    auto rec = [&](auto &self, int lo, int hi) -> void {
        int n = hi - lo, nu = n / 2, nv = n - nu, mid = lo + nu;
        if (n == 1) return;
        self(self, lo, mid), self(self, mid, hi);
        std::vector<T> u(a.begin() + lo, a.begin() + mid), v(a.begin() + mid, a.begin() + hi);
        std::vector<T> ru(u.rbegin(), u.rend()), rv(v.rbegin(), v.rend());
        auto z1 = z_function(ru), z2 = lcp_with(v, u), z3 = lcp_with(ru, rv), z4 = z_function(v);
        // repeats of length l centered at c, k1 and k2 are the matches to the left and right
        for (int c = 0; c < n; c++) {
            bool left = c < nu;
            int l = left ? nu - c : c - nu + 1;
            int k1 = left ? at(z1, nu - c) : z3[nv - 1 - (c - nu)];
            int k2 = left ? z2[c] : at(z4, c - nu + 1);
            int L = std::max(1, l - k2), R = std::min(l - left, k1);
            if (L > R) continue;
            if (left) res.push_back({lo + c - R, lo + c - L, l});
            else res.push_back({lo + c - R - l + 1, lo + c - L - l + 1, l});
        }
    };
    if (!a.empty()) rec(rec, 0, std::ssize(a));
    return res;
}
