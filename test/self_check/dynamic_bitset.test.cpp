#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/DynamicBitset.hpp"

// Checks DynamicBitset against std::vector<bool> on random operations.
using Naive = std::vector<bool>;

Naive to_naive(const DynamicBitset &b) {
    Naive v(b.size());
    for (int i = 0; i < b.size(); i++) v[i] = b[i];
    return v;
}

int main() {
    std::mt19937 rng(20261205);
    for (int n : {0, 1, 2, 63, 64, 65, 127, 128, 129, 200, 256, 300}) {
        auto rand_naive = [&] {
            Naive v(n);
            int mode = rng() % 3; // sparse, dense, uniform
            for (int i = 0; i < n; i++) v[i] = mode == 0 ? rng() % 10 == 0 : mode == 1 ? rng() % 10 != 0 : rng() & 1;
            return v;
        };
        auto from_naive = [&](const Naive &v) {
            DynamicBitset b(n);
            for (int i = 0; i < n; i++) b[i] = v[i];
            return b;
        };
        for (int iter = 0; iter < 2000; iter++) {
            Naive x = rand_naive(), y = rand_naive();
            DynamicBitset bx = from_naive(x), by = from_naive(y);
            assert(to_naive(bx) == x);
            // same string order as std::bitset: s[0] is bit n - 1
            std::string sx;
            for (int i = n - 1; i >= 0; i--) sx += x[i] ? '1' : '0';
            assert(bx.to_string() == sx && DynamicBitset(sx) == bx);
            if (n == 64 || n == 200) {
                std::string t = sx.substr(sx.size() - 64);
                assert(std::bitset<64>(t).to_string() == t);
                assert(DynamicBitset(t).to_ullong() == std::bitset<64>(t).to_ullong());
                assert(DynamicBitset(n, std::bitset<64>(t).to_ullong()).to_string().ends_with(t));
            }
            std::string sab = sx;
            for (auto &ch : sab) ch = ch == '1' ? 'b' : 'a';
            assert(bx.to_string('a', 'b') == sab && DynamicBitset(sab, 'a', 'b') == bx);
            assert(bx.all() == (std::ranges::count(x, true) == n));

            assert(bx.count() == std::ranges::count(x, true));
            assert(bx.any() == (std::ranges::count(x, true) > 0) && bx.none() == !bx.any());

            // find_next / find_prev for every i
            for (int i = -1; i <= n; i++) {
                int nx = n, pv = -1;
                for (int j = i + 1; j < n; j++) if (x[j]) { nx = j; break; }
                for (int j = std::min(i, n) - 1; j >= 0; j--) if (x[j]) { pv = j; break; }
                assert(bx.find_next(i) == nx && bx.find_prev(i) == pv);
            }
            assert(bx.find_first() == bx.find_next(-1) && bx.find_last() == bx.find_prev(n));

            auto zip = [&](auto f) {
                Naive z(n);
                for (int i = 0; i < n; i++) z[i] = f(x[i], y[i]);
                return z;
            };
            assert(to_naive(bx & by) == zip([](bool p, bool q) { return p && q; }));
            assert(to_naive(bx | by) == zip([](bool p, bool q) { return p || q; }));
            assert(to_naive(bx ^ by) == zip([](bool p, bool q) { return p != q; }));
            assert(to_naive(~bx) == zip([](bool p, bool) { return !p; }));

            // + and - as n-bit integers
            Naive sum(n), diff(n);
            for (int i = 0, c = 0; i < n; i++) {
                int s = x[i] + y[i] + c;
                sum[i] = s & 1, c = s >> 1;
            }
            for (int i = 0, c = 0; i < n; i++) {
                int s = x[i] - y[i] - c;
                diff[i] = s & 1, c = s < 0;
            }
            assert(to_naive(bx + by) == sum && to_naive(bx - by) == diff);

            int k = rng() % (n + 70);
            Naive sl(n), sr(n);
            for (int i = 0; i < n; i++) {
                if (i - k >= 0) sl[i] = x[i - k];
                if (i + k < n) sr[i] = x[i + k];
            }
            assert(to_naive(bx << k) == sl && to_naive(bx >> k) == sr);

            if (n >= 2) {
                int i = rng() % n;
                DynamicBitset c = bx;
                c.flip(i);
                Naive xi = to_naive(bx);
                xi[i] = !xi[i];
                assert(to_naive(c) == xi && c.test(i) == xi[i]);
                c.set(i), c.reset((i + 1) % n);
                assert(c[i] && !c[(i + 1) % n]);
                c[i] = c[(i + 1) % n];
                assert(!c[i]);
            }

            DynamicBitset all(n);
            all.set();
            assert(all.count() == n && all.flip().none() && all.set().reset().none());

            int m = rng() % (n + 70);
            DynamicBitset r = bx;
            r.resize(m);
            for (int i = 0; i < m; i++) assert(r[i] == (i < n && bx[i]));
            assert(r.count() == std::ranges::count(to_naive(r), true));
        }
    }
    std::stringstream ss("0010");
    DynamicBitset b;
    ss >> b;
    assert(b.size() == 4 && !b[0] && b[1] && !b[2] && !b[3]);
    std::ostringstream os;
    os << b << ' ' << std::bitset<4>("0010");
    assert(os.str() == "0010 0010");
    assert(DynamicBitset(10, 0b1011).to_string() == std::bitset<10>(0b1011).to_string());
    assert(DynamicBitset(3, 0b11111).to_string() == "111" && DynamicBitset(0, 5).size() == 0);
}
