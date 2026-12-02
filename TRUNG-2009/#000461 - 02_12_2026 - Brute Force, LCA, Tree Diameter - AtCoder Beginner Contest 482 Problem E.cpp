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
const int maxlog = 20;

int n;

vector<int> adj[maxn];
int color[maxn];

int up[maxn][maxlog];
int dist[maxn];
int time_in[maxn], time_out[maxn];
int timer = 0;

void make_lca(int index, int parent) {
  time_in[index] = ++timer;
  for (int exp = 1; exp < maxlog; exp++) {
    up[index][exp] = up[ up[index][exp - 1] ][exp - 1];
  }

  for (int x : adj[index]) {
    if (x == parent) continue;

    up[x][0] = index;
    dist[x] = dist[index] + 1;

    make_lca(x, index);
  }

  time_out[index] = timer;
}

bool is_lca(int a, int b) {
  return time_in[a] <= time_in[b] && time_out[a] >= time_out[b];
}

int get_lca(int a, int b) {
  if (is_lca(a, b)) return a;
  if (is_lca(b, a)) return b;

  for (int exp = maxlog - 1; exp >= 0; exp--) {
    int index = up[a][exp];
    if (index != 0 && !is_lca(index, b)) {
      a = index;
    }
  }
  return up[a][0];
}

int get_dist(int a, int b) {
  return dist[a] + dist[b] - (dist[get_lca(a, b)] << 1);
}


int deg[maxn];
pair<int, int> fnd_max_dist(int index, int parent, int dist) {
  pair<int, int> cand = {index, dist};

  for (int x : adj[index]) {
    if (x == parent) continue;

    pair<int, int> other_cand = fnd_max_dist(x, index, dist + 1);
    if (other_cand.second > cand.second) cand = other_cand;
  }
  return cand;
}

int fnd_diameter() {
  /// index - dist
  pair<int, int> end_point_1 = fnd_max_dist(1, 0, 0);
  pair<int, int> end_point_2 = fnd_max_dist(end_point_1.first, 0, 0);

  return get_dist(end_point_1.first, end_point_2.first);
}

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
    deg[a]++;
    deg[b]++;
  }

  for (int i = 1; i <= n; i++) cin >> color[i];

  make_lca(1, 0);

  int diameter = fnd_diameter();

  vector<int> leave; /// index
  leave.reserve(n);
  for (int i = 1; i <= n; i++) {
    if (deg[i] == 1) leave.push_back(i);
  }

  long long res = 0;
  for (int i = 0; i < leave.size(); i++) {
    for (int j = i + 1; j < leave.size(); j++) {
      if (color[leave[i]] != color[leave[j]]) continue;

      int d = get_dist(leave[i], leave[j]);
      if (d == diameter) res++;
    }
  }
  cout << res;
}
