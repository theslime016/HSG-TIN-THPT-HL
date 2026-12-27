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

const int maxn = 2e5 + 5;

int n, q;
int A[maxn];

vector<int> adj[maxn];
struct QUERY {
  int a, b;
  int w;
} Q[maxn];

struct BRUTE {
  int timein[maxn], timeout[maxn];
  int child[maxn];
  int best_child[maxn];
  int tag[maxn];
  int depth[maxn];
  int parent[maxn];

  void make_dfs(int index, int parent) {
    child[index] = 1;
    int best = 0;
    int bestc = -1;
    for (int x : adj[index]) {
      if (x == parent) continue;
      make_dfs(x, index);
      if (child[x] > best) {
        best = child[x];
        bestc = x;
      }
      child[index] += child[x];
    }
    best_child[index] = bestc;
  }

  int timer = 0;
  void make_hld(int index, int p, int head) {
    timein[index] = ++timer;
    depth[index] = depth[p] + 1;
    parent[index] = p;
    tag[index] = head;

    if (best_child[index] != -1) {
      make_hld(best_child[index], index, head);
    }

    for (int x : adj[index]) {
      if (x == p) continue;
      if (x == best_child[index]) continue;
      make_hld(x, index, x);
    }


    timeout[index] = timer;
  }

  int R[maxn];
  void build_hld() {
    for (int i = 1; i <= n; i++) {
      R[timein[i]] = A[i];
    }
    swap(R, A);
  }

  void update(int l, int r, int m) {
    for (int i = l; i <= r; i++) {
      A[i] %= m;
    }
  }
  long long fetch(int t) {
    long long res = 0;
    for (int i = 1; i <= n; i++) {
      res += A[i]%t;
    }
    return res;
  }

  void query_update(int a, int b, int m, int t) {
    while (tag[a] != tag[b]) {
      if (depth[ tag[a] ] < depth[ tag[b] ]) swap(a, b);
      update(timein[tag[a]], timein[a], m);
      a = parent[tag[a]];

    }

    if (depth[a] < depth[b]) swap(a, b);
    update(timein[b], timein[a], m);
  };

  void build() {
    depth[1] = 1;
    make_dfs(1, 0);
    make_hld(1, 0, 1);
    build_hld();
  }

  void solve() {
    build();
//#if _debug == 1
//    debug(timer);
//    for (int i = 1; i <= n; i++) {
//      debug(i, timein[i], timeout[i], A[i]);
//      debug(i, tag[i]);
//      cerr << endl;
//    }
//#endif // _debug

    for (int i = 1; i <= q; i++) {
      query_update(Q[i].a, Q[i].b, Q[i].w, i);
      cout << fetch(i) << '\n';
    }

#if _debug == 1
    debug(timer);
    for (int i = 1; i <= n; i++) {
      debug(i, timein[i], timeout[i], A[i]);
      debug(i, tag[i]);
      cerr << endl;
    }
#endif // _debug

  }
} brute;

struct SUB2 : BRUTE { /// SUBTASK 2
  int segment[maxn << 2][3];
  int lazy[maxn << 2];

  void build_segment(int index, int l, int r) {
    if (l == r) {
      segment[index][A[l]]++;
      return;
    }

    int mid = l + ((r - l) >> 1);
    build_segment(index << 1, l, mid);
    build_segment(index << 1 | 1, mid + 1, r);
    for (int i = 0; i < 3; i++) {
      segment[index][i] = segment[index << 1][i] + segment[index << 1 | 1][i];
    }
  }

  void apply(int index, int m) {
    if (m > 2) return;
    if (m == 2) {
      segment[index][2] = 0;
    } else if (m == 1) {
      segment[index][2] = segment[index][1] = 0;
    }
    if (lazy[index] != 1) lazy[index] = m;
  }

  void push_down(int index) {
    if (!lazy[index]) return;
    apply(index << 1, lazy[index]);
    apply(index << 1 | 1, lazy[index]);
    lazy[index] = 0;
  }

  void segment_update(int index, int l, int r, int ql, int qr, int m) {
    if (l > qr || r < ql) return;
    if (l >= ql && r <= qr) {
      apply(index, m);
      return;
    }

    push_down(index);

    int mid = l + ((r - l) >> 1);
    segment_update(index << 1, l, mid, ql, qr, m);
    segment_update(index << 1 | 1, mid + 1, r, ql, qr, m);
    for (int i = 0; i < 3; i++) {
      segment[index][i] = segment[index << 1][i] + segment[index << 1 | 1][i];
    }
  }

  void update(int l, int r, int m) {
    segment_update(1, 1, n, l, r, m);
  }

  void query_update(int a, int b, int m, int t) {
    while (tag[a] != tag[b]) {
      if (depth[ tag[a] ] < depth[ tag[b] ]) swap(a, b);
      update(timein[tag[a]], timein[a], m);
      a = parent[tag[a]];

    }

    if (depth[a] < depth[b]) swap(a, b);
    update(timein[b], timein[a], m);
  };

  void solve() {
    build();
    build_segment(1, 1, n);


    for (int i = 1; i <= q; i++) {
      query_update(Q[i].a, Q[i].b, Q[i].w, i);

      if (i > 2) {
        cout << segment[1][1] + segment[1][2] * 2 << '\n';
      } else if (i == 2) {
        cout << segment[1][1] << '\n';
      } else if (i == 1) {
        cout << 0 << '\n';
      }
    }


#if _debug == 1
    debug(segment[1][0], segment[1][1], segment[1][2]);

    for (int i = 1; i <= n; i++) {
      debug(i, A[i]);
    }
#endif // _debug


  }

  bool is_subtask() {
    for (int i = 1; i <= n; i++) {
      if (A[i] > 2) return false;
    }
    return true;
  }
} sub2;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("PINE.INP", "r", stdin);
  freopen("PINE.OUT", "w", stdout);

  cin >> n >> q;
  for (int i = 1; i <= n; i++) cin >> A[i];
  for (int i = 1; i < n; i++) {
    int a, b;
    cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  for (int i = 1; i <= q; i++) {
    cin >> Q[i].a >> Q[i].b >> Q[i].w;
  }

  if (sub2.is_subtask())
    return sub2.solve(), 0;

  return brute.solve(), 0;
}
