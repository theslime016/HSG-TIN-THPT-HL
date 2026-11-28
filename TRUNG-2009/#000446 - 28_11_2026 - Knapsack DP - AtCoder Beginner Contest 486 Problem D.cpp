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

const int maxn = 6005;
const long long inf = 1e18;
int n;

long long L[maxn], P[maxn];
long long dp[maxn]; /// level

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
    cin >> L[i] >> P[i];
  }

  if (L[n] > n) {
    cout << -1;
    return 0;
  }

  fill_n(dp, maxn, inf);
  dp[1] = 0;
  for (int i = 1; i <= n; i++) {
    if (L[i] > n) continue;
    for (int j = n; j >= L[i]; j--) {
      if (dp[j] != inf)
        dp[j + 1] = min(dp[j + 1], dp[j] + P[i]);
    }
  }

  if (dp[ L[n] ] != inf) {
    cout << P[n] + dp[ L[n] ];
  } else {
    cout << -1;
  }

}
