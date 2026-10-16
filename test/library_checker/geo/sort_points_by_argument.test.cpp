#define PROBLEM "https://judge.yosupo.jp/problem/sort_points_by_argument"

#include "Basic/DefaultCode.hpp"
#include "Geometry/Point.hpp"

using Pt = Point<long long>;

int group(const Pt &p) {
    if (p.y < 0) return 0;
    if (p.y == 0 && p.x >= 0) return 1;
    if (p.y > 0) return 2;
    return 3;
}

int main(){
    StarBurstStream;

    int n;
    cin >> n;

    vector<Pt> pts(n);
    for (int i = 0; i < n; i++) cin >> pts[i].x >> pts[i].y;

    ranges::sort(pts, [&](const Pt &a, const Pt &b){
        if (int A = group(a), B = group(b); A != B)
            return A < B;
        return cross(a, b) > 0;
    });

    for (auto p : pts) cout << p.x << " " << p.y << "\n";

}
