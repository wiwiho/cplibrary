#define PROBLEM "https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum"

#include <cassert>
#include <bits/stdc++.h>
#include "DataStructure/SegmentTree.hpp"

const long long INF = 1LL << 60;

struct Node {
    long long sum = 0, mx = 0, smx = -INF, mn = 0, smn = INF;
    long long tag_add = 0, tag_chmin = INF, tag_chmax = -INF;
    int len = 1, cnt_mx = 1, cnt_mn = 1;

    Node(long long val = 0): sum(val), mx(val), mn(val) {}

    bool add(long long val) {
        sum += val * len;
        mx += val; smx += val; mn += val; smn += val;
        tag_add += val; tag_chmin += val; tag_chmax += val;
        return true;
    }
    bool chmin(long long val) {
        if (val >= mx) return true;
        if (val > smx) {
            if (mx == mn) mn = val;
            if (mx == smn) smn = val;
            tag_chmin = val, sum += cnt_mx * (val - mx), mx = val;
            tag_chmax = std::min(tag_chmax, tag_chmin);
            return true;
        }
        return false;
    }
    bool chmax(long long val) {
        if (val <= mn) return true;
        if (val < smn) {
            if (mn == mx) mx = val;
            if (mn == smx) smx = val;
            tag_chmax = val, sum += cnt_mn * (val - mn), mn = val;
            tag_chmin = std::max(tag_chmax, tag_chmin);
            return true;
        }
        return false;
    }
};

Node operator+(const Node &l, const Node &r) {
    Node ret;
    ret.sum = l.sum + r.sum;
    ret.mx = std::max(l.mx, r.mx);
    ret.smx = std::max(l.mx == ret.mx ? l.smx : l.mx, r.mx == ret.mx ? r.smx : r.mx);
    ret.mn = std::min(l.mn, r.mn);
    ret.smn = std::min(l.mn == ret.mn ? l.smn : l.mn, r.mn == ret.mn ? r.smn : r.mn);
    ret.len = l.len + r.len;
    ret.cnt_mx = (ret.mx == l.mx ? l.cnt_mx : 0) + (ret.mx == r.mx ? r.cnt_mx : 0);
    ret.cnt_mn = (ret.mn == l.mn ? l.cnt_mn : 0) + (ret.mn == r.mn ? r.cnt_mn : 0);
    return ret;
}

void push(Node &p, Node &l, Node &r) {
    l.add(p.tag_add);
    l.chmin(p.tag_chmin);
    l.chmax(p.tag_chmax);
    r.add(p.tag_add);
    r.chmin(p.tag_chmin);
    r.chmax(p.tag_chmax);
    p.tag_add = 0; p.tag_chmin = INF; p.tag_chmax = -INF;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(0);

    int n, q;
    std::cin >> n >> q;
    std::vector<Node> a(n);
    for (int i = 0; i < n; i++) {
        long long v;
        std::cin >> v;
        a[i] = Node(v);
    }

    SegTree seg(a, std::plus<>(), push);

    while (q--) {
        int t, l, r;
        std::cin >> t >> l >> r;
        long long b;
        if (t != 3) std::cin >> b;
        if (t == 0) {
            seg.modify(l, r, [&](Node &v){ return v.chmin(b); });
        }
        else if (t == 1) {
            seg.modify(l, r, [&](Node &v){ return v.chmax(b); });
        }
        else if (t == 2) {
            seg.modify(l, r, [&](Node &v){ return v.add(b); });
        }
        else {
            std::cout << seg.query(l, r).sum << "\n";
        }
    }
}
