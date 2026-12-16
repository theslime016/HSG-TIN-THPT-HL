#include <bits/stdc++.h>
using namespace std;

#define _debug 0

#if _debug == 1
void logout() {cerr << endl;}
template<typename H, typename... T>
void logout(H h, T... t) {
  cerr << h << ", ";
  logout(t...);
}
#define debug(...) cerr << "[" << #__VA_ARGS__ << "]:" << endl, logout(__VA_ARGS__)

#else
#define debug(...) (void(0))

#endif // _debug

const int maxn = 3e5 + 5;
int n;

long long A[maxn];

pair<int, int> Q[maxn];
/// L - R

struct BRUTE { /// SUBTASK 1
  const long long inf = 1e18;

  void solve() {
    int res = 0;
    for (int i = 1; i <= n; i++) {
      int l = Q[i].first;
      int r = Q[i].second;

      long long max_val = -inf;
      for (int j = l; j <= r; j++) {
        max_val = max(max_val, A[j]);
      }

      if (A[i] < max_val) {
        A[i] = max_val;
        res = i;
      }
    }
    cout << res + 1;
  }

  bool is_subtask() {
    return n <= 500;
  }
} brute;

struct FULL { /// FULL
  static const int maxnode = maxn << 2;
  static const int padding = 524288;
  long long segment[maxn << 2];

  static const long long inf = 1e18;

  void update(int index, long long val) {
    index += padding;
    segment[index] = val;
    for (index >>= 1; index > 0; index >>= 1) {
      segment[index] = max(segment[index << 1], segment[index << 1 | 1]);
    }
  }

  long long fetch(int l, int r) {
    int s = padding + l - 1;
    int t = padding + r + 1;

    long long res = -inf;
    for (; s ^ t ^ 1; s >>= 1, t >>= 1) {
      if (~s & 1) res = max(res, segment[s ^ 1]);
      if (t & 1) res = max(res, segment[t ^ 1]);
    }
    return res;
  }


  void solve() {
    for (int i = 1; i <= n; i++) {
      segment[padding + i] = A[i];
    }

    for (int i = padding - 1; i > 0; i--) {
      segment[i] = max(segment[i << 1], segment[i << 1 | 1]);
    }


    int res = 0;
    for (int i = 1; i <= n; i++) {
      int l = Q[i].first;
      int r = Q[i].second;

      long long max_val = fetch(l, r);

      if (max_val > A[i]) {
        A[i] = max_val;
        update(i, max_val);
        res = i;
      }
    }

    cout << res + 1;
  }
} full;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("INCOME.INP", "r", stdin);
  freopen("INCOME.OUT", "w", stdout);

  cin >> n;
  for (int i = 1; i <= n; i++) cin >> A[i];
  for (int i = 1; i <= n; i++) {
    cin >> Q[i].first >> Q[i].second;
  }

//  return brute.solve(), 0;
  return full.solve(), 0;
}
