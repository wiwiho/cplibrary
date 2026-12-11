#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Misc/CyclicBitonicSearch.hpp"

std::mt19937 rng(7122);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

int main() {
    for (int it = 0; it < 200000; it++) {
        // a plateau of at most two at the minimum, a strict rise, a plateau at the maximum and a strict fall, rotated
        int lo = rnd(1, 2), up = rnd(0, 5), hi = rnd(1, 6), down = rnd(0, 5);
        std::vector<int> f;
        for (int i = 0; i < lo; i++) f.emplace_back(0);
        std::vector<int> rise(up), fall(down);
        for (auto &x : rise) x = rnd(1, 9);
        for (auto &x : fall) x = rnd(1, 9);
        std::ranges::sort(rise);
        rise.erase(std::ranges::unique(rise).begin(), rise.end());
        std::ranges::sort(fall, std::greater{});
        fall.erase(std::ranges::unique(fall).begin(), fall.end());
        f.insert(f.end(), rise.begin(), rise.end());
        for (int i = 0; i < hi; i++) f.emplace_back(10);
        f.insert(f.end(), fall.begin(), fall.end());
        std::ranges::rotate(f, f.begin() + rnd(0, std::ssize(f) - 1));
        int n = std::ssize(f);
        int i = cyclic_bitonic_search(n, [&](int a, int b) { return f[a] > f[b]; });
        assert(0 <= i && i < n && f[i] == 10);
    }
}
