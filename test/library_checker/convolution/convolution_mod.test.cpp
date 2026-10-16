#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod"

#include "Basic/DefaultCode.hpp"
#include "Polynomial/NTT.hpp"

const int MOD = 998244353;
using modint = ModInt<int, MOD>;

int main(){
    StarBurstStream;

    int n, m;
    cin >> n >> m;

    vector<modint> a(n), b(m);
    for (int i = 0; i < n; i++) cin >> a[i];
    for (int i = 0; i < m; i++) cin >> b[i];

    NTT<1 << 20, int, MOD, 3> ntt;
    vector<modint> c = ntt.convolution(a, b);
    for (int i = 0; i < ssize(c); i++)
        cout << c[i] << " \n"[i + 1 == ssize(c)];


}
