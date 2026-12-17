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
  int tar[maxn];
  vector<int> get_tar[maxn];

  int mark[maxn];

  void solve() {
    vector<int> task; /// tar_index
    task.reserve(n);
    for (int i = 1; i <= n; i++) {
      int max_val = -inf;

      for (int j = Q[i].first; j <= Q[i].second; j++) {
        max_val = max(A[j], max_val);
        get_tar[j].push_back(i);
      }

      tar[i] = max_val;
      if (A[i] < max_val) {
        task.push_back(i);
        mark[i] = 1;
      }
    }

    #if _debug == 1
    for (int i = 1; i <= n; i++) {
      debug(i, A[i], tar[i]);
      cerr << "get_tar: " << endl;
      for (int index : get_tar[i]) cerr << index << ' ';
      cerr << endl;
      cerr << endl;
    }

    #endif // _debug

    vector<int> new_task;
    int res = 0;
    while (task.size()) {
      for (int index : task) {
        A[index] = tar[index];
        mark[index] = 0;
      }

      for (int index : task) {
        for (int other : get_tar[index]) {
          tar[other] = max(tar[other], A[index]);
          if (tar[other] > A[other] && !mark[other]) {
            mark[other] = 1;
            new_task.push_back(other);
          }
        }
      }

      #if _debug == 1
      cerr << "A: ";
      for (int i = 1; i <= n; i++) {
        cerr << A[i] << ' ';
      }
      cerr << endl;
      #endif // _debug

      task.clear();
      swap(new_task, task);
      res++;
    }

    cout << res + 1;
  }

  bool is_subtask() {
    long long sum = 0;
    for (int i = 1; i <= n; i++) {
      sum += Q[i].second - Q[i].first;
    }
    return sum <= 1e6;
  }
} sub3;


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
    return brute.solve(), 0;

//  if (sub3.is_subtask())
//    return sub3.solve(), 0;

  return sub2.solve(), 0;

}
