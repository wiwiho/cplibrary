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

#ifdef zisk
void debug() { cerr << "\e[0m\n"; }
template<typename T>
concept TupleLike = requires(T x) { get<0>(x); };
template<typename T>
void _debug(T&& x) {
    if constexpr (ranges::range<T> && 
            !is_convertible_v<T, string_view>) {
        cerr << "{ "; for (auto&& i : x) _debug(i); 
        cerr << "} "; 
    } else if constexpr (TupleLike<T>) {
        cerr << "( ";
        apply([](auto&&... a){ (_debug(a), ...); }, x);
        cerr << ") ";
    } else cerr << x << " ";
}
void _debug_color(int color) { cerr << "\e[1;" << color << "m"; }
void _debug_many(auto&&... a) { (_debug(a), ...); }
void debug(auto&&... a) { 
    _debug_color(33);
    _debug_many(a...);
    debug();
}
#define safe debug(__PRETTY_FUNCTION__, __LINE__, "safe")
#define debug_name(a...) debug(string(#a), "=", a)
#else
#define safe void()
#define debug(...) void()
#define debug_name(...) void()
#endif

int main() {
    StarBurstStream;

}
