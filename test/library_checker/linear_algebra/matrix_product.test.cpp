#define PROBLEM "https://judge.yosupo.jp/problem/matrix_product"

#include "Basic/DefaultCode.hpp"
#include "Math/ModInt.hpp"
#include "Math/GaussJordanElimination.hpp"

int main(){
    StarBurstStream;

    int n, m, k;
    cin >> n >> m >> k;

    const ll MOD = 998244353;
    using modint = ModInt<ll, MOD>;
    using matrix = Matrix<modint>;

    matrix a(n, m), b(m, k);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            cin >> a[i][j];
    for (int i = 0; i < m; i++)
        for (int j = 0; j < k; j++)
            cin >> b[i][j];
    matrix c = a * b;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < k; j++)
            cout << c[i][j] << " \n"[j == k - 1];


}
