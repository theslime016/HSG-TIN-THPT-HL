#include <bits/stdc++.h>
using namespace std;

#define _debug 0

#if _debug == 1
void logout() {
  cerr << endl;
}
template<typename H, typename... T>
void logout(H h, T... t) {
  cerr << h << ", ";
  logout(t...);
}
#define debug(...) cerr << "[" << #__VA_ARGS__ << "]:" << endl, logout(__VA_ARGS__)

#else
#define debug(...) (void(0))

#endif // _debug

int t;

const long long mod = 1e9 + 22071997;
const int maxtest = 800;
int N[maxtest];
vector<int> A[maxtest];

struct BRUTE { /// SUBTASK 1
  static const int maxn = 2000;
  int S[maxn];
  int P[maxn];

  void solve() {

    for (int test = 1; test <= t; test++) {
      int n = N[test];

      /// i = swap(i, i + 1)
      iota(S + 1, S + n, 1);
      long long res = 0;
      do {
        for (int i = 1; i <= n; i++) P[i] = A[test][i];

        for (int i = 1; i < n; i++) {
          swap(P[ S[i] ], P[ S[i] + 1 ]);
        }

        int flag = 1;
        for (int i = 1; i <= n; i++) {
          if (P[i] != i) {
            flag = 0;
            break;
          }
        }
        if (flag) res = (res + 1) % mod;

      } while (next_permutation(S + 1, S + n));
      cout << res << '\n';
    }
  }

  bool is_subtask() {
    int sum = 0;
    for (int i = 1; i <= t; i++) {
      if (N[i] > 10) return false;
      sum += N[i];
    }
    return sum <= 30;
  }

} brute;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("TRAOGIAI.INP", "r", stdin);
  freopen("TRAOGIAI.OUT", "w", stdout);

  cin >> t;
  for (int i = 1; i <= t; i++) {
    cin >> N[i];
    A[i].resize(N[i] + 1);
    for (int j = 1; j <= N[i]; j++) {
      cin >> A[i][j];
    }
  }

  return brute.solve(), 0;

}
