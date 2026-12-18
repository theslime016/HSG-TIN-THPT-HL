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

const int maxn = 3005;
const long long mod = 1e9 + 7;

int n;
char S[maxn];

long long dp[maxn];
long long pref[maxn];

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n;
  for (int i = 1; i < n; i++) cin >> S[i];

  dp[1] = 1;
  for (int i = 2; i <= n; i++) {
    for (int j = 1; j <= n; j++) {
      pref[j] = (pref[j - 1] + dp[j])%mod;
    }

    for (int j = i; j >= 1; j--) {
      if (S[i - 1] == '<') {
        dp[j] = pref[j - 1];
      } else {
        dp[j] = ((pref[i - 1] - pref[j - 1])%mod + mod)%mod;
      }
    }
  }

  long long res = 0;
  for (int i = 1; i <= n; i++) {
    res = (res + dp[i])%mod;
  }
  cout << res;

}
