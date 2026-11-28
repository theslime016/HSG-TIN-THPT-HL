#include <bits/stdc++.h>
using namespace std;

#define _debug 1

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
vector<pair<int, long long>> adj[maxn];
/// edge_index - value

long long dp[maxn];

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
    for (int i = 1; i <= n; i++) adj[i].clear();

    for (int i = 1; i <= m; i++) {
      int a, b;
      long long val;
      cin >> a >> b >> val;
      adj[a].push_back({i, val});
      adj[b].push_back({i, val});
      edge[i] = {a, b, val, i};
      dp[i] = val;
    }

    sort(edge + 1, edge + m + 1);
    for (int i = 1; i <= m; i++) {
      int index = edge[i].index;
      int a = edge[i].a;
      int b = edge[i].b;

      for (const auto& x : adj[a]) {
        if (x.first == index)
          continue;
        if (x.second <= edge[i].val)
          continue;
        dp[x.first] = max(dp[x.first], dp[index] + x.second);
      }

      for (const auto& x : adj[b]) {
        if (x.first == index)
          continue;
        if (x.second <= edge[i].val)
          continue;
        dp[x.first] = max(dp[x.first], dp[index] + x.second);
      }
    }

    long long res = 0;
    for (int i = 1; i <= m; i++) {
      res = max(res, dp[i]);
    }
    cout << res << '\n';
  }
}
