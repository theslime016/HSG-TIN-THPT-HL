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

const int maxn = 1e5 + 5;

int n;
long long mod;

vector<int> adj[maxn];

long long res[maxn];

long long dp[maxn];
long long suff[maxn];

void make_dfs(int index, int parent) {
  dp[index] = 1;
  for (int x : adj[index]) {
    if (x == parent)
      continue;
    make_dfs(x, index);
    dp[index] = (dp[index] * (dp[x] + 1)) % mod;
  }

  suff[index] = dp[index] + 1;

  long long last_suff = 1;
  for (int i = (int)adj[index].size() - 1; i >= 0; i--) {
    if (adj[index][i] == parent)
      continue;
    suff[adj[index][i]] = last_suff * (dp[adj[index][i]] + 1) % mod;
    last_suff = suff[adj[index][i]];
  }
}

void make_dp(int index, int parent, long long up) {
  res[index] = (dp[index] * (up + 1)) % mod;

  long long left = 1;
  for (int i = 0; i < adj[index].size(); i++) {
    if (adj[index][i] == parent)
      continue;

    long long right = 1LL;
    if (i + 1 < adj[index].size()) {
      if (adj[index][i + 1] != parent) {
        right = suff[adj[index][i + 1]];
      } else if (i + 2 < adj[index].size()) {
        right = suff[adj[index][i + 2]];
      } else {
        right = 1LL;
      }
    }

    long long val = ((left * right)% mod * (up + 1)) % mod;

    make_dp(adj[index][i], index, val);

    left = left * (dp[adj[index][i]] + 1) % mod;
  }
}

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> mod;
  for (int i = 1; i < n; i++) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  make_dfs(1, 0);
  make_dp(1, 0, 0);

  for (int i = 1; i <= n; i++) {
    cout << res[i] << '\n';
  }

}
