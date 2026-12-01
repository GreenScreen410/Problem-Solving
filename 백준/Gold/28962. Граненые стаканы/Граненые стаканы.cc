#include <bits/stdc++.h>
using namespace std;

struct Point {
  long long x, y;
  long long cross(Point p) const { return x * p.y - y * p.x; }
};

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int n;
  long long v;
  cin >> n >> v;

  long long total_area2 = 0;
  while (n--) {
    int k;
    cin >> k;

    Point p0;
    cin >> p0.x >> p0.y;

    Point prev = p0;
    for (int i = 1; i < k; i++) {
      Point p;
      cin >> p.x >> p.y;
      total_area2 += prev.cross(p);
      prev = p;
    }

    total_area2 += prev.cross(p0);
  }

  cout << fixed << setprecision(6) << 2.0 * v / total_area2 << '\n';

  return 0;
}