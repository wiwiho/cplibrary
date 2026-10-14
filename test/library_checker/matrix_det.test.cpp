#define PROBLEM "https://judge.yosupo.jp/problem/matrix_det"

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

    GaussJordan elim(a);
    cout << elim.det << "\n";

}
