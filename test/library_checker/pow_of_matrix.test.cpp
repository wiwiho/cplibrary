#define PROBLEM "https://judge.yosupo.jp/problem/pow_of_matrix"

#include "Basic/DefaultCode.hpp"
#include "Math/ModInt.hpp"
#include "Math/Matrix.hpp"

int main(){
    StarBurstStream;

    int n;
    ll K;
    cin >> n >> K;

    const ll MOD = 998244353;
    using modint = ModInt<ll, MOD>;
    using matrix = Matrix<modint>;

    matrix a(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];

    matrix c = fast_pow(a, K, matrix::identity(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cout << c[i][j] << " \n"[j == n - 1];


}
