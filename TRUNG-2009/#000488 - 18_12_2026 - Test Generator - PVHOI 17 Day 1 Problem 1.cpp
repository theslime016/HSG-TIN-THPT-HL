#include <bits/stdc++.h>
using namespace std;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

long long rnd(long long l, long long r) {
  return uniform_int_distribution<long long>(l, r)(rng);
}

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("TRAOGIAI.INP", "w", stdout);

  int x = 10;

  int t = rnd(1, 3);
  cout << t << '\n';

  for (int i = 1; i <= t; i++) {
    int n = rnd(2, x);
    cout << n << '\n';

    vector<int> S(n);
    iota(S.begin(), S.end(), 1);

    int mode = rnd(1, 10);
    if (mode <= 8) {
      vector<int> T(n - 1);
      iota(T.begin(), T.end(), 0);
      shuffle(T.begin(), T.end(), rng);
      for (int x : T) swap(S[x], S[x + 1]);

      if (mode <= 2) {
        int a = rnd(0, n - 1);
        int b = rnd(0, n - 1);
        swap(S[a], S[b]);
      }
    } else {
      shuffle(S.begin(), S.end(), rng);
    }

    for (int x : S)
      cout << x << ' ';
    cout << '\n';
    cout << '\n';
  }
}
