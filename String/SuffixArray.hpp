#pragma once

// SA-IS, s[n - 1] = 0 must be the unique minimum and the others >= 1
inline std::vector<int> sa_is(const std::vector<int> &s) {
    const int n = std::ssize(s), z = std::ranges::max(s) + 1;
    if (n == 1) return {0};
    std::vector<int> c(z), sa(n);
    for (int x : s) c[x]++;
    std::partial_sum(c.begin(), c.end(), c.begin());
    std::vector<bool> t(n); // S-type
    t[n - 1] = true;
    for (int i = n - 2; i >= 0; i--) t[i] = s[i] == s[i + 1] ? t[i + 1] : s[i] < s[i + 1];
    auto is_lms = std::views::filter([&t](int x) { return x && t[x] && !t[x - 1]; });
    auto induce = [&] {
        for (auto x = c; int y : sa)
            if (y-- && !t[y]) sa[x[s[y] - 1]++] = y;
        for (auto x = c; int y : sa | std::views::reverse)
            if (y-- && t[y]) sa[--x[s[y]]] = y;
    };
    std::vector<int> lms, q(n);
    for (auto x = c; int i : std::views::iota(0, n) | is_lms) {
        q[i] = std::ssize(lms);
        lms.push_back(sa[--x[s[i]]] = i);
    }
    induce();
    std::vector<int> ns(lms.size());
    for (int j = -1, nz = 0; int i : sa | is_lms) {
        if (j >= 0) {
            int len = std::min({n - i, n - j, lms[q[i] + 1] - i});
            ns[q[i]] = nz += std::lexicographical_compare(s.begin() + j, s.begin() + j + len,
                    s.begin() + i, s.begin() + i + len);
        }
        j = i;
    }
    std::ranges::fill(sa, 0);
    for (auto x = c; int y : sa_is(ns) | std::views::reverse)
        y = lms[y], sa[--x[s[y]]] = y;
    induce();
    return sa;
}

// s is any random access range compared with <
struct SuffixArray {
    int n;
    // sa[i]: the i-th smallest suffix, rank[sa[i]] = i, lcp[i] = lcp of suffixes sa[i] and sa[i + 1]
    std::vector<int> sa, rank, lcp;
    SuffixArray(const auto &s): n(std::ssize(s)), rank(n), lcp(std::max(n - 1, 0)) {
        std::vector<int> t(n + 1);
        if constexpr (std::same_as<std::ranges::range_value_t<decltype(s)>, char>) {
            for (int i = 0; i < n; i++) t[i] = s[i] - CHAR_MIN + 1;
        } else {
            std::vector v(std::ranges::begin(s), std::ranges::end(s));
            std::ranges::sort(v);
            v.erase(std::ranges::unique(v).begin(), v.end());
            for (int i = 0; i < n; i++) t[i] = std::ranges::lower_bound(v, s[i]) - v.begin() + 1;
        }
        sa = sa_is(t);
        sa.erase(sa.begin());
        for (int i = 0; i < n; i++) rank[sa[i]] = i;
        for (int i = 0, h = 0; i < n; i++) {
            if (rank[i] == n - 1) { h = 0; continue; }
            int j = sa[rank[i] + 1];
            while (i + h < n && j + h < n && s[i + h] == s[j + h]) h++;
            lcp[rank[i]] = h;
            if (h > 0) h--;
        }
    }
};
