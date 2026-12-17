#define IGNORE

#include <cassert>
#include <bits/stdc++.h>
#include "Misc/OffsetVector.hpp"

int main() {
    {
        OffsetVector<long long> dp(-3, 3, 5);
        assert(dp.lo == -3 && dp.hi() == 3 && std::ranges::ssize(dp) == 7);
        for (int i = -3; i <= 3; i++) assert(dp[i] == 5), dp[i] = i * i;
        assert(&dp[-3] == &*dp.begin() && &dp[3] == &dp.a.back());
        assert(std::ranges::equal(dp, std::vector<long long>{9, 4, 1, 0, 1, 4, 9}));
        const auto &c = dp;
        static_assert(std::same_as<decltype(c[0]), const long long &>);
        static_assert(std::same_as<decltype(dp[0]), long long &>);
        assert(c[-2] == 4);
        std::ranges::fill(dp, 0);
        assert(dp[2] == 0);
    }
    {
        OffsetVector<bool> vis(5, 9);
        vis[7] = true;
        assert(!vis[5] && vis[7] && vis.hi() == 9);
    }
    {
        OffsetVector<OffsetVector<int>> g(-1, 1, OffsetVector<int>(-2, 2));
        g[-1][-2] = 3, g[1][2] = 4;
        assert(g[-1][-2] == 3 && g[1][2] == 4 && g[0][0] == 0);
    }
}
