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
const int maxtest = 2000;
int N[maxtest];
vector<int> A[maxtest];

struct BRUTE { /// SUBTASK 1
  static const int maxn = 1000;
  int S[maxn]; /// i = swap(i, i + 1)
  int B[maxn]; /// copy of A
  void solve() {
    for (int test = 1; test <= t; test++) {
      int n = N[test];

      int fix = 0;
      for (int i = 1; i <= n; i++) {
        if (A[test][i] == i) {
          fix = 1;
          break;
        }
      }

      if (fix) {
        cout << 0 << '\n';
        continue;
      }

      iota(S, S + n, 0);
      long long res = 0;
      do {
        for (int i = 1; i <= n; i++)
          B[i] = A[test][i];
        for (int i = 1; i < n; i++) {
          swap(B[S[i]], B[S[i] + 1]);
        }

        int flag = 1;
        for (int i = 1; i <= n; i++) {
          if (B[i] != i) {
            flag = 0;
            break;
          }
        }
        if (flag)
          res = (res + 1) % mod;
      } while (next_permutation(S + 1, S + n));

      cout << res << '\n';
    }
  }

  bool is_subtask() {
    int sum = 0;
    for (int i = 1; i <= t; i++) {
      sum += N[i];
      if (N[i] > 10)
        return false;
    }
    return sum <= 30;
  }
} brute;

struct FULL { /// FULL
  static const int maxn = 2000;
  char T[maxn];

  long long dp[maxn];
  long long pref[maxn];

  void solve() {
    for (int i = 1; i <= t; i++) {
      int n = N[i];

      int fix = 0;
      for (int j = 1; j <= n; j++) {
        if (A[i][j] == j) {
          fix = 1;
          break;
        }
      }

      if (fix) {
        cout << 0 << '\n';
        continue;
      }

      for (int k = 1; k < n; k++) {
        T[k] = '#';
      }

      int flag = 0;
      for (int j = 1; j <= n; j++) {
        int start = j;
        int stop = A[i][j];

        int norm = '<';
        int unorm = '>';

        if (start > stop) {
          swap(start, stop);
          swap(norm, unorm);
        }
        stop--;

        for (int k = start; k <= min(stop - 1, n - 2); k++) {
          if (T[k] != '#' && T[k] != norm) {
            flag = 1;
            break;
          }
          T[k] = norm;
        }

        if (flag) {
          break;
        }

        if (start - 1 >= 1) {
          if (T[start - 1] != '#' && T[start - 1] != unorm) {
            flag = 1;
            break;
          }
          T[start - 1] = unorm;
        }

        if (stop <= n - 2) {
          if (T[stop] != '#' && T[stop] != unorm) {
            flag = 1;
            break;
          }
          T[stop] = unorm;
        }
      }

      #if _debug == 1
      cerr << "T: " << endl;
      for (int j = 1; j <= n - 2; j++) {
        cerr << T[j] << ' ';
      }
      cerr << endl;
      debug(flag);
      cerr << endl;
      cerr << endl;
      #endif // _debug

      if (flag) {
        cout << 0 << '\n';
        continue;
      }

      dp[1] = 1;
      for (int j = 2; j <= n - 1; j++) {
        for (int k = 1; k <= n - 1; k++) {
          pref[k] = (pref[k - 1] + dp[k])%mod;
        }

        for (int k = j; k >= 1; k--) {
          if (T[j - 1] == '>') {
            dp[k] = ((pref[j - 1] - pref[k - 1])%mod + mod)%mod;
          } else {
            dp[k] = pref[k - 1];
          }
        }
      }

      long long res = 0;
      for (int k = 1; k <= n - 1; k++) {
        res = (res + dp[k]) % mod;
      }
      cout << res << '\n';
    }
  }

} full;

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

//  return brute.solve(), 0;
  return full.solve(), 0;

}
