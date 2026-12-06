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

int n, m;

vector<pair<int, int>> S, T;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  #if _debug == 1
  freopen("input.inp", "r", stdin);

  #elif _debug == 2
  freopen("input.inp", "r", stdin);

  #else

  #endif // _debug

  cin >> n >> m;
  S.reserve(n);
  T.reserve(m);

  for (int i = 1; i <= n; i++) {
    int x, y;
    cin >> x >> y;
    S.push_back({x, y});
  }

  for (int i = 1; i <= m; i++) {
    int x, y;
    cin >> x >> y;
    T.push_back({x, y});
  }

  sort(S.begin(), S.end());
  sort(T.begin(), T.end());

  pair<int, int> v1 = {T[0].first - S[0].first, T[0].second - S[0].second};
  pair<int, int> v2 = {T[m - 1].first - S[n - 1].first, T[m - 1].second - S[n - 1].second};

  vector<pair<int, int>> local; /// S + vector -> T
  local.reserve((n << 1));
  for (const auto& t : S) {
    local.push_back({t.first + v1.first, t.second + v1.second});
    local.push_back({t.first + v2.first, t.second + v2.second});
  }

  sort(local.begin(), local.end());
  local.erase(unique(local.begin(), local.end()), local.end());

  if (local == T) {
    cout << (v1 == v2 ? 1 : 2) << '\n';
    cout << v1.first << ' ' << v1.second << '\n';
    if (v1 != v2) cout << v2.first << ' ' << v2.second << '\n';
  } else {
    cout << -1;
  }

}
