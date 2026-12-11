#pragma once

// an index i such that better(j, i) is false for all j, where better(a, b) says that f(a) > f(b)
// for f that is bitonic up to rotation: rising then falling, with plateaus only at the maximum
// and at most two equal values at the minimum
template<typename Better>
int cyclic_bitonic_search(int n, Better better) {
    if (n == 1) return 0;
    // the maximum is in (l, r]; rv: f rises at 0
    int l = 0, r = n;
    bool rv = better(1, 0);
    while (r - l > 1) {
        int m = (l + r) / 2;
        // below f(0), m is past the maximum iff f rises at 0; otherwise iff f falls at m
        if (better(0, m) ? rv : better(m, (m + 1) % n)) r = m;
        else l = m;
    }
    return r % n;
}
