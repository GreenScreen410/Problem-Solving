#include <bits/stdc++.h>
using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(nullptr);

  int K;
  cin >> K;

  long long x = 0, area = 0;
  for (int i = 0; i < K; i++) {
    char direction;
    cin >> direction;

    switch (direction) {
    case 'N':
      area += x;
      break;
    case 'S':
      area -= x;
      break;
    case 'E':
      x++;
      break;
    case 'W':
      x--;
      break;
    }
  }

  cout << abs(area) << '\n';

  return 0;
}