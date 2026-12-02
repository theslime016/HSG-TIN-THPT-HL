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

int n;

vector<int> adj[maxn];
int color[maxn];

pair<int, int> make_diameter(int index, int parent, int dist) {
  pair<int, int> cand = {dist, index};

  for (int x : adj[index]) {
    if (x == parent)
      continue;

    cand = max(cand, make_diameter(x, index, dist + 1));
  }
  return cand;
}

pair<int, int> get_diameter() {
  pair<int, int> end_point_1 = make_diameter(1, 0, 0);
  pair<int, int> end_point_2 = make_diameter(end_point_1.second, 0, 0);
  return end_point_2;
}

int to_dist[maxn];
pair<int, int> get_center(int diameter, int k, int end_point) {

  auto make_dfs = [&](int index, int parent, int dist, const auto& self) -> int {
    to_dist[dist] = index;
    if (dist == diameter)
      return true;

    for (int x : adj[index]) {
      if (x == parent)
        continue;
      if (self(x, index, dist + 1, self))
        return true;
    }

    return false;
  };

  for (int x : adj[end_point]) {
    to_dist[0] = end_point;
    if (make_dfs(x, end_point, 1, make_dfs)) {
      return make_pair(to_dist[k], to_dist[k + 1]);
    }
  }
  return {-1, -1};
}

int current_cnt[maxn];
int cnt[maxn][2]; /// color - cnt

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n;
  for (int i = 1; i < n; i++) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }
  for (int i = 1; i <= n; i++)
    cin >> color[i];

  pair<int, int> diameter = get_diameter();
  int diameter_len = diameter.first;
  int end_point = diameter.second;
  int k = diameter_len >> 1;
  if (diameter_len%2 == 0) {
    int center = get_center(diameter_len, k, end_point).first;

    vector<int> task_to_clear{};
    auto make_dfs = [&](int index, int parent, int dist, const auto& self) -> void {
      if (dist == k) {
        current_cnt[ color[index] ]++;
        task_to_clear.push_back({color[index]});
      }

      for (int x : adj[index]) {
        if (x == parent)
          continue;
        self(x, index, dist + 1, self);
      }
    };

    long long res = 0;
    for (int x : adj[center]) {
      make_dfs(x, center, 1, make_dfs);
      for (int c : task_to_clear) {
        if (current_cnt[c]) {
          res += 1LL * cnt[c][0] * current_cnt[c];
          cnt[c][0] += current_cnt[c];
          current_cnt[c] = 0;
        }
      }
      task_to_clear.clear();
    }
    cout << res;
  } else {
    pair<int, int> center = get_center(diameter_len, k, end_point);

    auto make_dfs = [&](int index, int parent, int dist, int flag, const auto& self) -> void {
      if (dist == k) {
        cnt[ color[index] ][flag]++;
      }

      for (int x : adj[index]) {
        if (x == parent) continue;
        self(x, index, dist + 1, flag, self);
      }
    };

    for (int flag = 0; flag <= 1; flag++) {
      make_dfs(center.first, center.second, 0, flag, make_dfs);
      swap(center.first, center.second);
    }

    long long res = 0;
    for (int i = 1; i <= n; i++) {
      res += 1LL * cnt[i][0] * cnt[i][1];
    }
    cout << res;
  }
}
