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

const long long mod = 1e9 + 7;
const int maxn = 105;
const int maxk = 1e5 + 5;

int A[maxn];
long long dp[maxk];
long long pref[maxk];

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  int n, k;
  cin >> n >> k;
  for (int i = 1; i <= n; i++)
    cin >> A[i];

  dp[0] = 1;
  pref[0] = 1;
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= k; j++) {
      pref[j] = (pref[j - 1] + dp[j])%mod;
    }


    for (int j = k; j > 0; j--) {
      long long last = j - A[i] - 1 >= 0 ? pref[j - A[i] - 1] : 0LL;
      dp[j] = ((pref[j] - last)%mod + mod)%mod;
    }
  }


  cout << dp[k];
}
