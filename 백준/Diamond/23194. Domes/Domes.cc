#include <bits/stdc++.h>
using namespace std;

template <typename T = long long> struct Point {
  T x, y;
  auto operator<=>(const Point &) const = default;

  Point operator+(Point b) const { return {x + b.x, y + b.y}; }
  Point operator-(Point b) const { return {x - b.x, y - b.y}; }
  Point operator*(T s) const { return {x * s, y * s}; }
  Point operator/(T s) const { return {x / s, y / s}; }

  static int sign(T v) { return (v > 0) - (v < 0); }
  T dot(Point b) const { return x * b.x + y * b.y; }
  T cross(Point b) const { return x * b.y - y * b.x; }
  int ccw(Point b, Point c) const { return sign((b - *this).cross(c - *this)); }
  T norm2() const { return x * x + y * y; }
  T dist2(Point b) const { return (*this - b).norm2(); }
  long double norm() const { return hypotl((long double)x, (long double)y); }
  long double dist(Point b) const { return (*this - b).norm(); }
};

template <typename T = long long> struct Line {
  Point<T> p, q;
  long double angle;

  Line(Point<T> p, Point<T> q) : p(p), q(q) { angle = atan2l(q.y - p.y, q.x - p.x); }
};

vector<Point<long double>> half_plane_intersection(const auto &lines, long double bound = 0, long double eps = 1e-12L) {
  using P = Point<long double>;
  struct HalfPlane {
    P p, dir;
  };

  vector<HalfPlane> planes;
  planes.reserve(lines.size() + 4);
  auto add = [&](P p, P q) {
    P dir = q - p;
    long double length = hypotl(dir.x, dir.y);
    if (length == 0) return;
    planes.push_back({p, dir / length});
  };
  for (const auto &line : lines) {
    add({(long double)line.p.x, (long double)line.p.y}, {(long double)line.q.x, (long double)line.q.y});
  }
  if (bound > 0) {
    P a{-bound, -bound}, b{bound, -bound}, c{bound, bound}, d{-bound, bound};
    add(a, b);
    add(b, c);
    add(c, d);
    add(d, a);
  }
  auto half = [](P d) { return d.y < 0 || (d.y == 0 && d.x < 0); };
  ranges::sort(planes, [&](const HalfPlane &a, const HalfPlane &b) {
    bool ha = half(a.dir), hb = half(b.dir);
    if (ha != hb) return ha < hb;
    long double c = a.dir.cross(b.dir);
    if (c != 0) return c > 0;
    return a.dir.cross(b.p - a.p) < 0;
  });

  auto outside = [&](const HalfPlane &h, P p) { return h.dir.cross(p - h.p) < -eps; };
  auto intersect = [](const HalfPlane &a, const HalfPlane &b) {
    long double t = (b.p - a.p).cross(b.dir) / a.dir.cross(b.dir);
    return a.p + a.dir * t;
  };

  deque<HalfPlane> hull;
  for (const auto &h : planes) {
    if (!hull.empty() && fabsl(hull.back().dir.cross(h.dir)) <= eps) {
      if (hull.back().dir.dot(h.dir) < 0) return {};
      if (h.dir.cross(hull.back().p - h.p) >= 0) continue;
      hull.pop_back();
    }
    while (hull.size() >= 2 && outside(h, intersect(hull[hull.size() - 2], hull.back()))) hull.pop_back();
    while (hull.size() >= 2 && outside(h, intersect(hull[0], hull[1]))) hull.pop_front();
    hull.push_back(h);
  }

  while (hull.size() >= 2 && fabsl(hull.back().dir.cross(hull.front().dir)) <= eps) {
    if (hull.back().dir.dot(hull.front().dir) < 0) return {};
    if (hull.front().dir.cross(hull.back().p - hull.front().p) >= 0)
      hull.pop_front();
    else
      hull.pop_back();
  }
  while (hull.size() > 2 && outside(hull.front(), intersect(hull[hull.size() - 2], hull.back()))) hull.pop_back();
  while (hull.size() > 2 && outside(hull.back(), intersect(hull[0], hull[1]))) hull.pop_front();
  if (hull.size() < 3) return {};

  vector<P> polygon;
  for (int i = 0, n = ssize(hull); i < n; i++) {
    const auto &a = hull[i];
    const auto &b = hull[(i + 1) % n];
    if (a.dir.cross(b.dir) <= eps) return {};
    P p = intersect(a, b);
    if (polygon.empty() || (p - polygon.back()).norm2() > eps * eps) polygon.push_back(p);
  }
  if (polygon.size() > 1 && (polygon.front() - polygon.back()).norm2() <= eps * eps) polygon.pop_back();
  if (polygon.size() < 3) return {};

  long double area2 = 0;
  for (int i = 2; i < ssize(polygon); i++) {
    area2 += (polygon[i - 1] - polygon[0]).cross(polygon[i] - polygon[0]);
  }
  if (area2 <= eps * eps) return {};
  return polygon;
}

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  long long dx, dy;
  int n;
  cin >> dx >> dy >> n;
  vector<Point<>> domes(n);
  for (auto &[x, y] : domes) cin >> x >> y;
  vector<int> perm(n);
  for (int &x : perm) {
    cin >> x;
    x--;
  }

  vector<Line<>> lines = {
      {{0, 0}, {dx, 0}},
      {{dx, 0}, {dx, dy}},
      {{dx, dy}, {0, dy}},
      {{0, dy}, {0, 0}},
  };
  lines.reserve(4 + n * (n - 1) / 2);
  for (int i = 0; i < n; i++) {
    for (int j = i + 1; j < n; j++) {
      lines.push_back({domes[perm[j]], domes[perm[i]]});
    }
  }

  auto poly = half_plane_intersection(lines);
  long double area2 = 0;
  for (int i = 2; i < ssize(poly); i++) {
    area2 += (poly[i - 1] - poly[0]).cross(poly[i] - poly[0]);
  }
  cout << fixed << setprecision(6) << area2 / 2 << '\n';

  return 0;
}