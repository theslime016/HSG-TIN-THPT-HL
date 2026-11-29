#include <bits/stdc++.h>
using namespace std;

#define _debug 1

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

const int maxn = 2005;
const long long inf = 1e18;
const long long mod = 998244353;

long long dp[maxn][2]; /// flag:is_last_y?

int main() {
  cin.tie(0)->sync_with_stdio(0);

  #if _debug == 1
  freopen("input.inp", "r", stdin);

  #elif _debug == 2
  freopen("input.inp", "r", stdin);

  #else

  #endif // _debug

  string S, X, Y;
  cin >> S >> X >> Y;

  int s_size = S.size();
  int x_size = X.size();
  int y_size = Y.size();

  S = '#' + S;
  X = '#' + X;
  Y = '#' + Y;

  auto check = [&](int start, const string& other)
  -> long long {
    int other_size = (int)other.size() - 1;
    long long ways = 1;

    if (start + other_size - 1 > s_size) return 0;

    for (int i = 1; i <= other_size; i++) {
      int index = start + i - 1;
      if (S[index] == '?' || other[i] == '?') {
        if (S[index] == other[i]) ways = (ways * 2LL) % mod;
        continue;
      }

      if (S[index] != other[i]) return 0;
    }

    return ways;
  };

  dp[0][0] = 1;
  for (int i = 1; i <= s_size; i++) {
    long long w1 = check(i, X);
    long long w2 = check(i, Y);

    if (w1 > 0) {
      int stop_index = i + x_size - 1;
      if (dp[i - 1][0] != 0)
        dp[stop_index][0] = (dp[stop_index][0] + (dp[i - 1][0] * w1)%mod) % mod;
      if (dp[i - 1][1] != 0)
        dp[stop_index][0] = (dp[stop_index][0] + (dp[i - 1][1] * w1)%mod) % mod;
    }

    if (w2 > 0) {
      int stop_index = i + y_size - 1;
      if (dp[i - 1][0] != 0)
        dp[stop_index][1] = (dp[stop_index][1] + (dp[i - 1][0] * w2)%mod) % mod;
    }
  }

  #if _debug == 1
  for (int i = 0; i <= s_size; i++) {
    debug(i, dp[i][0], dp[i][1]);
  }
  newline;
  for (int i = 1; i <= s_size; i++) {
    debug(i, check(i, X), check(i, Y));
  }

  #endif // _debug

  long long res = (dp[s_size][0] + dp[s_size][1]) % mod;
  cout << res;
}
