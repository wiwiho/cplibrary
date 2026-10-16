#define PROBLEM "https://cses.fi/problemset/task/2195"
#define IGNORE

#include "Basic/DefaultCode.hpp"
#include "Geometry/Point.hpp"
#include "Geometry/ConvexHull.hpp"

using Pt = Point<int, 0, long long>;

int main(){
    StarBurstStream;
    
    int n;
    cin >> n;

    vector<Pt> pts(n);
    for (int i = 0; i < n; i++) cin >> pts[i].x >> pts[i].y;

    auto convex_hull = get_convex_hull_nonstrict(pts);

    cout << ssize(convex_hull) << "\n";
    for (auto id : convex_hull) {
        auto p = pts[id];
        cout << p.x << " " << p.y << "\n";
    }

}
