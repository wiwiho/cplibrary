#pragma once

// res[i] is the length of the longest palindrome centered at i / 2:
// at s[i / 2] for even i, between s[(i - 1) / 2] and s[(i + 1) / 2] for odd i
// s[l, r) is a palindrome iff res[l + r - 1] >= r - l
std::vector<int> manacher(const auto &s) {
    int n = std::ssize(s), m = 2 * n + 1;
    if (n == 0) return {};
    // positions of "#s0#s1#...#", odd ones are characters
    auto eq = [&](int a, int b) { return a % 2 == 0 || s[a / 2] == s[b / 2]; };
    std::vector<int> p(m);
    for (int i = 0, l = 0, r = -1; i < m; i++) { // [l, r] is the palindrome with the largest r
        int k = i > r ? 1 : std::min(p[l + r - i], r - i + 1);
        while (i - k >= 0 && i + k < m && eq(i - k, i + k)) k++;
        p[i] = k;
        if (i + k - 1 > r) l = i - k + 1, r = i + k - 1;
    }
    std::vector<int> res(m - 2);
    for (int i = 0; i < m - 2; i++) res[i] = p[i + 1] - 1;
    return res;
}
