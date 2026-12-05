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

int n, q;

struct EDGE {
  int to;
  int value;
  int index;

  bool operator<(const EDGE& other) {
    return index < other.index;
  }

  bool operator==(const EDGE& other) {
    return to == other.to && value == other.value && index == other.index;
  }

};

vector<EDGE> adj[maxn]; /// from -> edge

struct DSU {
  int n;
  int data[maxn];
  int bucket[maxn];

  void init(int _n) {
    n = _n;
    iota(data, data + n + 1, 0);
    fill_n(bucket, maxn, 1);
  }

  int fnd(int index) {
    if (data[index] == index)
      return index;
    return data[index] = fnd(data[index]);
  }

  void make_union(int a, int b) {
    a = fnd(a);
    b = fnd(b);
    if (a != b) {
      if (bucket[a] < bucket[b])
        swap(a, b);
      bucket[a] += bucket[b];
      data[b] = a;
    }
  }
} dsu;

int time_in[maxn], low[maxn];
int in_stack[maxn];
int timer = 0;

vector<int> st;

void make_dfs(int index, int last_edge) {
  time_in[index] = ++timer;
  low[index] = time_in[index];

  st.push_back(index);
  in_stack[index] = 1;

  for (const auto& x: adj[index]) {
    if (x.index == last_edge)
      continue;

    if (!time_in[x.to]) {
      make_dfs(x.to, x.index);
      low[index] = min(low[index], low[x.to]);
    } else if (in_stack[x.to] != 2) {
      low[index] = min(low[index], time_in[x.to]);
    }
  }

  if (low[index] == time_in[index]) {
    while (!st.empty()) {
      int other_index = st.back();
      st.pop_back();
      in_stack[other_index] = 2;

#if _debug == 1
      debugtitle;
      debug(index, other_index);
#endif // _debug

      dsu.make_union(index, other_index);

      if (other_index == index)
        break;
    }
  }
}

int indeg[maxn];
int table[maxn];

vector<pair<int, int>> new_adj[maxn];
/// to-value

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> q;
  for (int i = 1; i <= q; i++) {
    int a, b, c;
    cin >> c >> a >> b;
    adj[a].push_back({b, c, i});
  }

  dsu.init(n);

  for (int i = 1; i <= n; i++) {
    if (!time_in[i])
      make_dfs(i, 0);
  }

#if _debug == 1
  for (int i = 1; i <= n; i++) {
    debug(i, dsu.fnd(i), time_in[i], low[i]);
  }
#endif // _debug

  for (int i = 1; i <= n; i++) {
    int fnd_index = dsu.fnd(i);

    for (const auto& x : adj[i]) {
      int other_index = dsu.fnd(x.to);
      if (x.value == 1 && other_index == fnd_index) {
        cout << "No";
        exit(0);
      }

      if (other_index != fnd_index) {
        new_adj[fnd_index].push_back({other_index, x.value});
      }

    }
  }

  vector<int> new_vertex;
  new_vertex.reserve(n);
  for (int i = 1; i <= n; i++) {
    if (i == dsu.data[i]) {
      new_vertex.push_back(i);

      sort(new_adj[i].begin(), new_adj[i].end());
      new_adj[i].erase(unique(new_adj[i].begin(), new_adj[i].end()), new_adj[i].end());

      for (const auto& x : new_adj[i]) {
        indeg[x.first]++;
      }

    }
  }

#if _debug == 1
  for (int i = 1; i <= n; i++) {
    debug(i, indeg[i]);
  }

  for (int index : new_vertex) {
    cerr << "adj: " << index << endl;
    for (const auto& x : new_adj[index])
      cerr << x.first << ":" << x.second << ' ';
    newline;
    newline;
  }

#endif // _debug

  deque<int> dq; /// vertex_index
  for (int index : new_vertex) {
    if (indeg[index] == 0) {
      dq.push_back(index);
      table[index] = 1;
    }
  }

  while (!dq.empty()) {
    int index = dq.front();
    dq.pop_front();

    for (const auto& x : new_adj[index]) {
      int req_tar = table[index] + x.second;

      table[x.first] = max(table[x.first], req_tar);
      indeg[x.first]--;

      if (indeg[x.first] == 0) {
        dq.push_back(x.first);
      }
    }

  }

  cout << "Yes" << '\n';
  for (int i = 1; i <= n; i++) {
    int fnd_index = dsu.fnd(i);
    if (table[fnd_index] == 0)
      cout << 1 << ' ';
    else
      cout << table[fnd_index] << ' ';
  }

}
