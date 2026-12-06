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

const int maxn = 2e5 + 5;
const int maxcoor = 1e6 + 5;

int n, m;

pair<int, int> S[maxn], T[maxn];
unordered_map<long long, int> visited;
/// coor -> visited

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    cin >> S[i].first >> S[i].second;
  }

  auto get_coor = [&](pair<int, int> t) {
    return 1LL * (t.first - 1) * maxcoor + t.second;
  };

  for (int i = 1; i <= m; i++) {
    cin >> T[i].first >> T[i].second;
    visited.insert({get_coor(T[i]), 0});
  }

  vector<pair<int, int>> op; /// x - y
  op.reserve(n);

  for (int i = 1; i <= m; i++) {
    if (visited[get_coor(T[i])])
      continue;

    int best_index = 0;
    int best_cnt = 0;
    for (int j = 1; j <= n; j++) {
      int d1 = T[i].first - S[j].first;
      int d2 = T[i].second - S[j].second;

      int ok = 1;
      int cnt = m;
      for (int k = 1; k <= n; k++) {
        int x = S[k].first + d1;
        int y = S[k].second + d2;

        if (visited.count(get_coor({x, y}))) {
          cnt -= visited[get_coor({x, y})];
        } else {
          ok = 0;
          break;
        }
      }

      if (ok && best_cnt < cnt) {
        best_index = j;
        best_cnt = cnt;
      }
    }

    if (best_index == 0) {
      cout << -1;
      exit(0);
    }

    int d1 = T[i].first - S[best_index].first;
    int d2 = T[i].second - S[best_index].second;
    op.push_back({d1, d2});

    for (int k = 1; k <= n; k++) {
      int x = S[k].first + d1;
      int y = S[k].second + d2;

      visited[get_coor({x, y})] = 1;
    }

    if (op.size() > 2) {
      cout << -1;
      exit(0);
    }
  }

  cout << op.size() << '\n';
  for (const auto& t : op) {
    cout << t.first << ' ' << t.second << '\n';
  }

}
