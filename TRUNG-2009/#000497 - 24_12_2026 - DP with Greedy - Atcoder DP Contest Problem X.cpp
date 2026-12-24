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

const int maxn = 1e3 + 5;
const int maxval = 2e4 + 5;

int n;
struct BLOCK {
  int w, s;
  long long v;
} A[maxn];

long long dp[maxval];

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
    cin >> A[i].w >> A[i].s >> A[i].v;
  }

  sort(A + 1, A + n + 1, [&](const BLOCK& a, const BLOCK& b) {
    return a.w + a.s < b.w + b.s;
  });

  memset(dp, -1, sizeof dp);
  dp[0] = 0;
  for (int i = 1; i <= n; i++) {
    for (int up = A[i].s; up >= 0; up--) {
      if (dp[up] != -1) {
        int total = up + A[i].w;
        dp[total] = max(dp[total], dp[up] + A[i].v);
      }
    }
  }

  cout << *max_element(dp, dp + maxval);

}
