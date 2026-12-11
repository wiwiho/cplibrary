#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Geometry/PolarAngle.hpp"

// Checks polar_compare against angles from atan2 with small coordinates, where distinct
// directions are far apart, and a few exact cases with large coordinates.

using Pt = Point<int>;

std::mt19937 rng(1);
int rnd(int l, int r) { return std::uniform_int_distribution<int>(l, r)(rng); }

// angle from base counterclockwise to a, in [0, 2pi)
long double arg_from(const Pt &a, const Pt &base) {
    long double t = std::atan2((long double)cross(base, a), (long double)dot(base, a));
    return t < 0 ? t + 2 * std::numbers::pi_v<long double> : t;
}

int main() {
    for (int it = 0; it < 2000; it++) {
        int c = it % 2 ? 2 : 30;
        Pt base;
        while (base == Pt()) base = Pt(rnd(-c, c), rnd(-c, c));
        std::vector<Pt> v(rnd(1, 40));
        for (auto &p : v) p = Pt(rnd(-c, c), rnd(-c, c));
        v.emplace_back(base * 2);
        v.emplace_back(-base);

        auto cmp_ref = [&](const Pt &a, const Pt &b) {
            if (a == Pt() || b == Pt()) return a == Pt() && b != Pt();
            long double x = arg_from(a, base), y = arg_from(b, base);
            if (std::abs(x - y) > 1e-12) return x < y;
            return dist2(a) < dist2(b);
        };
        for (auto &a : v) {
            assert(half_plane(a, base) == (a != Pt() && arg_from(a, base) >= std::numbers::pi_v<long double> - 1e-12));
            for (auto &b : v) assert(polar_compare(a, b, base) == cmp_ref(a, b));
        }
        auto w = v;
        std::ranges::sort(w, [&](const Pt &a, const Pt &b) { return polar_compare(a, b, base); });
        assert(std::ranges::is_sorted(w, cmp_ref));
    }

    // the default base is (1, 0); directions 1e-18 apart
    const int B = 1'000'000'000;
    assert(polar_compare(Pt(B, 1), Pt(B - 1, 1)));
    assert(!polar_compare(Pt(B - 1, 1), Pt(B, 1)));
    assert(polar_compare(Pt(-B, 1), Pt(-B, -1)));
    assert(polar_compare(Pt(1, 0), Pt(B, 0)) && !polar_compare(Pt(B, 0), Pt(1, 0)));
    assert(polar_compare(Pt(B, -1), Pt(-B, -1)) == false);
    assert(polar_compare(Pt(-B, -1), Pt(B, -1)));
}
