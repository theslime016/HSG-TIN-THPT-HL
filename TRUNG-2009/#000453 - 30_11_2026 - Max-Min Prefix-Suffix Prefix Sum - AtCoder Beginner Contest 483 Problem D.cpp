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
long long pref[maxn];

long long max_pref[maxn], min_pref[maxn];
long long max_suff[maxn], min_suff[maxn];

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
    pref[i] = pref[i - 1] + A[i];
  }

  for (int i = 1; i <= n; i++) {
    max_pref[i] = max(max_pref[i - 1], pref[i]);
    min_pref[i] = min(min_pref[i - 1], pref[i]);
  }

  max_suff[n + 1] = -inf;
  min_suff[n + 1] = inf;
  for (int i = n; i >= 1; i--) {
    max_suff[i] = max(max_suff[i + 1], pref[i]);
    min_suff[i] = min(min_suff[i + 1], pref[i]);
  }

  #if _debug == 1
  for (int i = 1; i <= n; i++) {
    debug(i, max_pref[i], min_pref[i]);
  }
  newline;
  for (int i = n; i >= 1; i--) {
    debug(i, max_suff[i], min_suff[i]);
  }
  newline;
  #endif // _debug

  long long best = max_pref[n] - min_pref[n] + 1;
  for (int i = 1; i <= n; i++) {
    long long up = max(max_pref[i - 1], max_suff[i] - 2LL * A[i]);
    long long down = min(min_pref[i - 1], min_suff[i] - 2LL * A[i]);

    #if _debug == 1
    debug(i, up, down);
    #endif // _debug

    best = max(best, up - down + 1);
  }
  cout << best;
}
