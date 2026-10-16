#define PROBLEM "https://judge.yosupo.jp/problem/inverse_matrix"

#include "Basic/DefaultCode.hpp"
#include "Math/ModInt.hpp"
#include "Math/GaussJordanElimination.hpp"

int main(){
    StarBurstStream;

    int n;
    cin >> n;

    const ll MOD = 998244353;
    using modint = ModInt<ll, MOD>;
    using matrix = Matrix<modint>;

    matrix a(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> a[i][j];

    GaussJordan elim(a, true);
    if (elim.rank < n) {
        cout << "-1\n";
        return 0;
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cout << elim.inv[i][j] << " \n"[j == n - 1];


}
