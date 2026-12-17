#pragma once

// indices in [lo, hi], both inclusive
template<typename T>
struct OffsetVector {
    int lo;
    std::vector<T> a;
    OffsetVector(int _lo, int _hi, const T &v = T()): lo(_lo), a(_hi - _lo + 1, v) {}
    int hi() const { return lo + int(a.size()) - 1; }
    decltype(auto) operator[](this auto &self, int i) { return self.a[i - self.lo]; }
    auto begin(this auto &self) { return self.a.begin(); }
    auto end(this auto &self) { return self.a.end(); }
};
