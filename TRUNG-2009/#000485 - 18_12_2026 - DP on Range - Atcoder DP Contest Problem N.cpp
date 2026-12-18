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

const long long inf = 1e18;
const int maxn = 405;

int n;
long long A[maxn];

long long pref[maxn];
long long dp[maxn][maxn]; /// cost from i -> j

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n;
  for (int i = 1; i <= n; i++) cin >> A[i];

  for (int i = 1; i <= n; i++) pref[i] = pref[i - 1] + A[i];

  auto get_pref = [&](int l, int r) {
    return pref[r] - pref[l - 1];
  };

  for (int i = 1; i <= n; i++) dp[i][i] = 0;

  for (int len = 2; len <= n; len++) {
    for (int i = 1; i + len - 1 <= n; i++) {
      int right = i + len - 1;
      int left = i;
      dp[left][right] = inf;
      for (int mid = i; mid < right; mid++) {
        dp[left][right] = min(dp[left][right], dp[left][mid] + dp[mid + 1][right] + get_pref(left, right));
      }
    }
  }

  cout << dp[1][n];

}
