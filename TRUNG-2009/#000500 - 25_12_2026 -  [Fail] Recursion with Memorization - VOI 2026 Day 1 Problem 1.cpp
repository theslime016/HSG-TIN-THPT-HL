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

const int maxn = 700;
const int maxquery = 1e5 + 5;

int n, q;
int x, y;

int A[maxn];
pair<int, int> Q[maxquery]; /// l - r

struct BRUTE { /// FULL
  static const long long inf = 1e18;
  long long dp[maxn][maxn];

  long long make_dp(int cnt1, int cnt2) {
    if (dp[cnt1][cnt2] != -1)
      return dp[cnt1][cnt2];
    if (cnt1 + cnt2 < x + y)
      return dp[cnt1][cnt2] = inf;

#if _debug == 1
    cerr << "start: " << cnt1 << ' ' << cnt2 << endl;
    cerr << endl;
#endif // _debug

    long long res = inf;
    for (int up1 = 0; up1 <= min(cnt1, x); up1++) {
      int up2 = x - up1;
      if (up2 > cnt2)
        continue;

      int rem1 = cnt1 - up1;
      int rem2 = cnt2 - up2;
      for (int down1 = 0; down1 <= min(rem1, y); down1++) {
        int down2 = y - down1;

#if _debug == 1
        debug(cnt1, cnt2);
        debug(up1, up2, down1, down2);
        debug(rem1, rem2);
        cerr << endl;
#endif // _debug

        if (down2 > rem2)
          continue;

        int new2 = cnt2 - up2 - down2 + up1;
        int new1 = cnt1 - up1 - down1 + down2;
        /// up2 -> 0
        /// down1 -> 0

        if (new1 == cnt1 && new2 == cnt2)
          continue;

        long long other = make_dp(new1, new2);
        res = min(res, other + 1);

#if _debug == 1
        debug(new1, new2);
        debug(other);
        cerr << endl;
#endif // _debug
      }
    }
    return dp[cnt1][cnt2] = res;
  }

  int pref[maxn][3];
  void solve() {
    for (int i = 1; i <= n; i++) {
      for (int j = 0; j < 3; j++) {
        pref[i][j] += pref[i - 1][j];
      }
      pref[i][ A[i] ]++;
    }

//#if _debug == 1
//    for (int nx = 0; nx <= 5; nx++) {
//      for (int ny = 0; ny + nx <= 5; ny++) {
//        x = nx;
//        y = ny;
//        for (int i = 0; i <= 100; i++) {
//          for (int j = 0; j <= 100; j++) {
//            make_dp(x, y);
//          }
//        }
//      }
//    }
//    return;
//#endif // _debug

    memset(dp, -1, sizeof dp);
    dp[0][0] = 0;

//    #if _debug == 1
//    freopen("log.txt", "w", stderr);
//    make_dp(0, 2);
//    return;
//    #endif // _debug

    make_dp(pref[n][1], pref[n][2]);
    for (int i = 1; i <= q; i++) {
      int l = Q[i].first;
      int r = Q[i].second;

      int cnt1 = pref[r][1] - pref[l - 1][1];
      int cnt2 = pref[r][2] - pref[l - 1][2];
      long long res = make_dp(cnt1, cnt2);
      if (res == inf)
        cout << -1 << '\n';
      else
        cout << res << '\n';
    }
  }
} brute;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("LIGHT.INP", "r", stdin);
  freopen("LIGHT.OUT", "w", stdout);

  cin >> n >> q >> x >> y;
  for (int i = 1; i <= n; i++) {
    cin >> A[i];
  }
  for (int i = 1; i <= q; i++) {
    cin >> Q[i].first >> Q[i].second;
  }

  return brute.solve(), 0;

}
