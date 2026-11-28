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
#define debugtitle cerr << __PRETTY_FUNCTION__ << " line: " << __LINE__ << endl
#define newline cerr << endl

#else
#define debug(...) (void(0))
#define debugtitle (void(0))
#define newline (void(0))

#endif // _debug

const int maxn = 2e5 + 5;
int n, m;

struct EDGE {
  int a, b;
  long long val;
  int index;

  bool operator<(const EDGE& other) const {
    return val < other.val;
  }

} edge[maxn];

long long dp[maxn]; /// end at vertex

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  int t;
  cin >> t;
  while (t--) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) dp[i] = 0;

    for (int i = 1; i <= m; i++) {
      int a, b;
      long long val;
      cin >> a >> b >> val;
      edge[i] = {a, b, val, i};
    }

    sort(edge + 1, edge + m + 1);
    for (int i = 1; i <= m; ) {

      int j = i;
      while (j <= m && edge[i].val == edge[j].val)
        j++;

      vector<pair<int, long long>> task; /// index - value
      for (int k = i; k < j; k++) {
        int index = edge[k].index;
        int a = edge[k].a;
        int b = edge[k].b;
        long long val = edge[k].val;
        if (a == b) {
          task.push_back({a, dp[a] + val});
        } else {
          task.push_back({a, dp[b] + val});
          task.push_back({b, dp[a] + val});
        }
      }

      for (const auto& x : task) {
        dp[x.first] = max(dp[x.first], x.second);
      }

      i = j;
    }

    long long res = 0;
    for (int i = 1; i <= n; i++) {
      res = max(res, dp[i]);
    }
    cout << res << '\n';
  }
}
