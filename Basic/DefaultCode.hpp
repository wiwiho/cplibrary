#include <cassert>
#include <bits/stdc++.h>
using namespace std;

#define StarBurstStream ios_base::sync_with_stdio(false); cin.tie(0);
#define iter(a) a.begin(), a.end()
#define pb emplace_back

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;

void print_range(ranges::range auto &&r, char sep=' ', char end='\n') {
    bool first = true;
    for (auto i : r) {
        if (!first && sep) cout << sep;
        first = false;
        cout << i;
    }
    if (end) cout << end;
}
