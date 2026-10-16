#pragma once

template<typename T, typename Op = std::plus<>>
struct BIT {
    int n;
    T identity;
    Op op;
    std::vector<T> bit;
    static int lowbit(int x) {
        return x & -x;
    }
    BIT(int _n, T _identity = T(0), const Op &_op = Op()): 
        n(_n), identity(_identity), op(_op), bit(n + 1, identity) {}
    void modify(int x, T val) {
        for (; x <= n; x += lowbit(x))
            bit[x] = op(bit[x], val);
    }
    T query(int x) {
        T ans = identity;
        for (; x > 0; x -= lowbit(x))
            ans = op(ans, bit[x]);
        return ans;
    }
};
