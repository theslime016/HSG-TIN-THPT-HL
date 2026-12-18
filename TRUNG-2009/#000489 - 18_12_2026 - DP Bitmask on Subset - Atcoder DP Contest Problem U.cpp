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

const int maxn = 20;
const int maxmask = 1 << 17;

int n;

long long A[maxn][maxn];

long long cost[maxmask];
long long dp[maxmask];

int main() {
  cin.tie(0)->sync_with_stdio(0);

  #if _debug == 1
  freopen("input.inp", "r", stdin);

  #elif _debug == 2
  freopen("input.inp", "r", stdin);

  #else

  #endif // _debug

  cin >> n;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      cin >> A[i][j];
    }
  }

  for (int mask = 1; mask < (1 << n); mask++) {
    int bit = __builtin_ctz(mask);
    int other = mask ^ (1 << bit);

    cost[mask] = cost[other];
    for (int i = 0; i < n; i++) {
      if ((mask >> i) & 1) {
        cost[mask] += A[i + 1][bit + 1];
      }
    }
  }

  for (int mask = 1; mask < (1 << n); mask++) {
    dp[mask] = cost[mask];
    for (int sub = mask; sub > 0; sub--, sub &= mask) {
      dp[mask] = max(dp[mask], dp[sub] + dp[mask ^ sub]);
    }
  }

  cout << dp[(1 << n) - 1];
}
