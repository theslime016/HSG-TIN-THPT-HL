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
#define debugtitle cerr << __PRETTY_FUNCTION__ << " line: " << __LINE__ << endl
#define newline cerr << endl

#else
#define debug(...) (void(0))
#define debugtitle (void(0))
#define newline (void(0))

#endif // _debug

const int maxn = 2e5 + 5;
const long long inf = 1e18;
int n;

long long A[maxn];
long long dp[maxn][2];

long long make_dp() {
  long long res = 0;

  dp[0][1] = -inf;
  for (int i = 1; i <= n; i++) {
    dp[i][0] = max(0LL, dp[i - 1][0]) + A[i];
    dp[i][1] = max(max(0LL, dp[i - 1][0]) - A[i], dp[i - 1][1] + A[i]);
    res = max({res, dp[i][0], dp[i][1]});
  }
  return res;
}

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
    cin >> A[i];
  }

  long long up = make_dp();

  for (int i = 1; i <= n; i++) A[i] = -A[i];
  long long down = make_dp();

  cout << max(up, down) + 1;
}
