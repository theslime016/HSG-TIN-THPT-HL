#include <bits/stdc++.h>
using namespace std;

#define _debug 1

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

const int maxn = 3e5 + 5;
const int inf = 1e9 + 7;
int n;

int A[maxn];
pair<int, int> Q[maxn];

struct BRUTE { /// SUBTASK 1
  void solve() {
    vector<pair<int, int>> task;

    int res = 0;
    do {
      for (const auto& x : task) {
        A[x.first] = x.second;
      }
      task.clear();

      for (int i = 1; i <= n; i++) {
        int l = Q[i].first;
        int r = Q[i].second;

        int max_val = -inf;
        for (int j = l; j <= r; j++) {
          max_val = max(A[j], max_val);
        }

        if (max_val > A[i]) {
          task.push_back({i, max_val});
        }

      }

      res++;
    }  while (!task.empty());
    cout << res;
  }

  bool is_subtask() {
    return n <= 500;
  }
} brute;

struct SUB2 { /// SUBTASK 2
  static const int maxlog = 20;
  int table[maxlog][maxn];

  void build() {
    for (int i = 1; i <= n; i++) {
      table[0][i] = A[i];
    }

    for (int exp = 1; exp < maxlog; exp++) {
      for (int i = 1; i + (1 << exp) - 1 <= n; i++) {
        table[exp][i] = max(table[exp - 1][i], table[exp - 1][i + (1 << (exp - 1))]);
      }
    }

  }

  int B[maxn];

  void solve() {
    int res = 0;
    int change = 1;
    memcpy(B + 1, A + 1, n * sizeof(int));
    while (change) {
      change = 0;
      build();

      for (int i = 1; i <= n; i++) {
        int l = Q[i].first;
        int r = Q[i].second;

        int len = r - l + 1;
        int exp = __lg(len);
        int max_val = max(table[exp][l], table[exp][r - (1 << exp) + 1]);
        B[i] = max(max_val, A[i]);
        if (B[i] > A[i]) {
          change = 1;
        }
      }

      res++;
      memcpy(A + 1, B + 1, n * sizeof(int));
    }
    cout << res;
  }

} sub2;

struct SUB3 { /// SUBTASK 3
  static const int maxedge = 2e6 + 5;
  vector<int> adj[maxn];

  int B[maxn];
  int timein[maxn];

  void solve() {
    for (int i = 1; i <= n; i++) {
      for (int j = Q[i].first; j <= Q[i].second; j++) {
        adj[j].push_back(i);
      }
    }

    deque<pair<int, int>> dq; /// index - value

    iota(B, B + n + 1, 0);
    sort(B + 1, B + n + 1, [&](const int x, const int y) {
      return A[x] > A[y];
    });

    for (int i = 1; i <= n;) {
      int j = i;
      for (; j <= n; j++) {
        if (A[B[j]] != A[B[i]])
          break;
        if (timein[B[j]])
          continue;
        dq.push_back({B[j], 1});
        timein[B[j]] = 1;
      }
      i = j;

      while (!dq.empty()) {
        int index = dq.front().first;
        int time = dq.front().second;
        dq.pop_front();

        for (int x : adj[index]) {
          if (timein[x])
            continue;
          dq.push_back({x, time + 1});
          timein[x] = time + 1;
        }
      }

    }

    int res = 0;
    for (int i = 1; i <= n; i++) {
      res = max(res, timein[i]);
    }

    cout << res;
  }

  bool is_subtask() {
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
      sum += Q[i].second - Q[i].first;
    }
    return sum <= 1e6;
  }
} sub3;

struct FULL { /// FULL
  static const int maxnode = maxn << 1;
  vector<int> adj[maxnode];

  int timein[maxnode];
  int B[maxn];

  void solve() {
    for (int i = 1; i <= n; i++) {
      int l = n + Q[i].first - 2;
      int r = n + Q[i].second;

      int tar = n + i - 1;

      for (; l ^ r ^ 1; l >>= 1, r >>= 1) {
        if (~l & 1)
          adj[l ^ 1].push_back(tar);
        if (r & 1)
          adj[r ^ 1].push_back(tar);
      }
    }

    iota(B + 1, B + n + 1, n);
    sort(B + 1, B + n + 1, [&](const int x, const int y) {
      return A[x - n + 1] > A[y - n + 1];
    });

    deque<pair<int, int>> dq; /// index - value

    for (int i = 1; i <= n;) {
      int j = i;
      for (; j <= n; j++) {
        if (A[B[j] - n + 1] != A[B[i] - n + 1]) break;
        if (timein[B[j]]) continue;

        dq.push_back({B[j], 1});
      }
      i = j;

      while (!dq.empty()) {
        int index = dq.front().first;
        int dist = dq.front().second;
        dq.pop_front();

        if (timein[index]) continue;

        timein[index] = dist;

        if (index > 1) {
          int parent = index >> 1;
          if (!timein[parent]) dq.push_front({parent, dist});
        }

        for (int x : adj[index]) {
          if (timein[x]) continue;
          dq.push_back({x, dist + 1});
        }
      }

    }

    int res = 0;
    for (int i = 1; i < (n << 1); i++) {
      res = max(res, timein[i]);
    }

    cout << res;

  }
} full;


int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("INCOME.INP", "r", stdin);
  freopen("INCOME.OUT", "w", stdout);

  cin >> n;
  for (int i = 1; i <= n; i++)
    cin >> A[i];
  for (int i = 1; i <= n; i++) {
    cin >> Q[i].first >> Q[i].second;
  }

  if (brute.is_subtask())
    return sub2.solve(), 0;

  if (sub3.is_subtask())
    return sub3.solve(), 0;

  return full.solve(), 0;

}
