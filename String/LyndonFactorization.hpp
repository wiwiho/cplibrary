#pragma once

// Duval: s = w_0 w_1 ... w_{k-1} with w_0 >= w_1 >= ... >= w_{k-1},
// each a Lyndon word (strictly smaller than all its proper suffixes)
// returns 0 = a_0 < a_1 < ... < a_k = n with w_i = s[a_i, a_{i+1})
std::vector<int> lyndon_factorization(const auto &s) {
    int n = std::ssize(s);
    std::vector<int> res{0};
    for (int i = 0; i < n;) {
        int j = i + 1, k = i;
        for (; j < n && !(s[j] < s[k]); j++) k = s[k] < s[j] ? i : k + 1;
        for (; i <= k; i += j - k) res.push_back(i + j - k);
    }
    return res;
}

// the smallest i such that s[i, n) + s[0, i) is the minimum rotation
int min_rotation(const auto &s) {
    int n = std::ssize(s), res = 0;
    for (int i = 0; i < n;) { // Duval on s + s
        res = i;
        int j = i + 1, k = i;
        for (; j < 2 * n && !(s[j % n] < s[k % n]); j++) k = s[k % n] < s[j % n] ? i : k + 1;
        while (i <= k) i += j - k;
    }
    return res;
}
