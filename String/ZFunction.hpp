#pragma once

// z[i] = lcp of s and s[i, n), z[0] = n
std::vector<int> z_function(const auto &s) {
    int n = std::ssize(s);
    std::vector<int> z(n);
    if (n > 0) z[0] = n;
    for (int i = 1, l = 0, r = 0; i < n; i++) { // s[l, r) = s[0, r - l) with the largest r
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    return z;
}
