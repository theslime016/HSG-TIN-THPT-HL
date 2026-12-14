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

const int maxn = 2e5 + 5;
int n, k;

vector<int> adj[maxn];
long long C[maxn];

long long dp[maxn][2];

long long make_from_cand(int index, int type, const vector<int>& cand) {
  int m = cand.size();

  long long res = 0;
  for (int i = m - 1, b = 1; i >= 0; b++) {
    long long local = 0;
    int flag = 1;
    for (int j = 1; j <= k && i >= 0; j++, i--) {
      long long diff = dp[cand[i]][1] - dp[cand[i]][0];
      if (diff < 0) {
        flag = 0;
        break;
      } else {
        local += diff;
      }

    }

    local -= C[index];

    if (local >= 0 || (type && b == 1)) {
      res += local;
    } else {
      break;
    }

    if (!flag)
      break;
  }
  return res;
}

void make_dp(int index, int parent) {
  vector<int> cand;
  for (int x : adj[index]) {
    if (x == parent)
      continue;

    make_dp(x, index);
    cand.push_back(x);
  }

  long long base = 0;
  for (int x : cand) {
    base += dp[x][1];
  }

  #if _debug == 1
  debug(index, base);
  #endif // _debug

  sort(cand.begin(), cand.end(), [&](const int a, const int b) {
    long long da = dp[a][1] - dp[a][0];
    long long db = dp[b][1] - dp[b][0];

    return da < db;
  });

  #if _debug == 1
  debug(index);
  cerr << "cand: " << endl;
  for (int x : cand) cerr << x << ' ';
  cerr << endl;
  cerr << endl;
  #endif // _debug

  dp[index][0] = min(base, base - make_from_cand(index, 0, cand));

  cand.push_back(0);
  dp[index][1] = base - make_from_cand(index, 1, cand);
}


int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> k;
  for (int i = 1; i < n; i++) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  for (int i = 1; i <= n; i++)
    cin >> C[i];

  make_dp(1, 0);

  #if _debug == 1
  for (int i = 1; i <= n; i++) {
    debug(i, dp[i][0], dp[i][1]);
  }
  #endif // _debug

  cout << dp[1][0];

}
