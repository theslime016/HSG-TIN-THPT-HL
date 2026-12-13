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
int t;

struct BRUTE { /// SUBTASK 1
  int n, m, l;
  int M[maxn], L[maxn];
  long long cost_M[maxn], cost_L[maxn];

  int from[maxn];
  void make(int start, int len, long long* cost, int* S) {
    iota(from, from + len, 0);
    do {

      long long local = 0;
      for (int i = 0, j = start; i < len; i++, j = (j + 1) % n) {
        local += min(abs(S[from[i]] - j), n - abs(S[from[i]] - j));
      }
      cost[start] = min(cost[start], local);

    } while (next_permutation(from, from + len));
  }

  void solve() {
    while (t--) {
      cin >> n >> m >> l;

      for (int i = 0; i < m; i++) {
        cin >> M[i];
      }
      for (int i = 0; i < l; i++) {
        cin >> L[i];
      }

      for (int x = 0; x < n; x++) {
        cost_M[x] = cost_L[x] = 1e18;
        make(x, m, cost_M, M);
        make(x, l, cost_L, L);
      }

      long long res = 1e18;
      for (int x = 0; x < n; x++) {
        for (int y = 0; y < n; y++) {
          int d = (y - x + n) % n;
          if (d < m || d + l > n)
            continue;

          res = min(res, cost_M[x] + cost_L[y]);
        }
      }

      cout << res << '\n';
    }
  }
} brute;

struct SUBTASK1 { /// SUBTASK 1
  int n, m, l;
  int M[maxn], L[maxn];

  static const int maxmask = 1 << 10;
  static const long long inf = 1e18;
  long long dp[maxmask];

  int get_dist(int a, int b) {
    int d = abs(a - b);
    return min(d, n - d);
  }

  long long make_dp(long long* cost, int* S, int len, int start) {
    int max_mask = 1 << len;
    for (int i = 0; i < max_mask; i++)
      dp[i] = inf;
    dp[0] = 0;
    for (int mask = 0; mask < max_mask; mask++) {
      int next_index = __builtin_popcountll(mask);
      if (next_index >= len)
        continue;
      for (int to = 0; to < len; to++) {
        if ((mask >> to) & 1)
          continue;
        int next_pos = (start + to) % n;
        int next_mask = mask | (1 << to);

        dp[next_mask] = min(dp[next_mask], dp[mask] + get_dist(S[next_index], next_pos));
      }
    }
    return dp[max_mask - 1];
  }

  long long cost_M[maxn];
  long long cost_L[maxn];
  void solve_local() {
    for (int i = 0; i < n; i++) {
      cost_M[i] = make_dp(cost_M, M, m, i);
      cost_L[i] = make_dp(cost_L, L, l, i);
    }

    long long res = inf;
    for (int x = 0; x < n; x++) {
      for (int y = 0; y < n; y++) {
        int d = (y - x + n) % n;
        if (d < m || d + l > n)
          continue;
        res = min(res, cost_M[x] + cost_L[y]);
      }
    }
    cout << res << '\n';
  }


  void solve() {
    while (t--) {
      cin >> n >> m >> l;
      for (int i = 0; i < m; i++)
        cin >> M[i];
      for (int i = 0; i < l; i++)
        cin >> L[i];
      solve_local();
    }
  }

} subtask1;

struct FULL { /// FULL
  const long long inf = 1e18;

  int n, m, l;
  int M[3 * maxn], L[3 * maxn];

  long long T_M[3 * maxn], T_L[3 * maxn];
  /// T[j] = S[j] - j
  long long pref_M[3 * maxn], pref_L[3 * maxn];
  /// pref T

  void make_copy(int* S, int len, long long* T, long long* pref) {
    sort(S, S + len);

    for (int i = 0; i < len; i++) {
      S[i + len] = S[i] + n;
      S[i + (len << 1)] = S[i] + (n << 1);
    }

    for (int j = 0; j < 3 * len; j++) {
      T[j] = S[j] - j;
      pref[j] = T[j];
      if (j > 0)
        pref[j] += pref[j - 1];
    }
  }

  long long cost_M[maxn << 1], cost_L[maxn << 1];
  /// cost with start

  long long get_range(int l, int r, long long* pref) {
    if (l > r)
      return 0;
    return pref[r] - (l > 0 ? pref[l - 1] : 0);
  }

  long long get_cost(int* S, int len, int start, int k, long long* T, long long* pref) {
    int l = k - 1, r = k + len - 1;
    for (int d = r - l; d > 0; d >>= 1) {
      while (l + d <= r && T[l + d] <= start - k)
        l += d;
    }

    long long res = get_range(l + 1, r, pref) - 1LL * (r - l) * (start - k);
    res += 1LL * (l - k + 1) * (start - k) - get_range(k, l, pref);

    return res;
  }

  void make_cost(int* S, int len, long long* T, long long* pref, long long* cost) {
    for (int k = 0, start = n; start < (n << 1); start++) {
      long long this_cost = get_cost(S, len, start, k, T, pref);
      while (k + 1 <= (len << 1)) {
        long long other_cost = get_cost(S, len, start, k + 1, T, pref);
        if (other_cost <= this_cost) {
          this_cost = other_cost;
          k++;
        } else {
          break;
        }
      }

      cost[start - n] = cost[start] = this_cost;
    }
  }

  void solve() {
    while (t--) {
      cin >> n >> m >> l;
      for (int i = 0; i < m; i++)
        cin >> M[i];
      for (int i = 0; i < l; i++)
        cin >> L[i];

      make_copy(M, m, T_M, pref_M);
      make_copy(L, l, T_L, pref_L);

      make_cost(M, m, T_M, pref_M, cost_M);
      make_cost(L, l, T_L, pref_L, cost_L);

#if _debug == 1
      freopen("log.txt", "w", stderr);
      for (int i = 0; i < 3 * m; i++) {
        debug(i, M[i], T_M[i], pref_M[i]);
      }
      newline;
      for (int i = 0; i < 3 * l; i++) {
        debug(i, L[i], T_L[i], pref_L[i]);
      }

      newline;
      for (int i = 0; i < (n << 1); i++) {
        debug(i, cost_M[i], cost_L[i]);
      }

      newline;
      newline;
#endif // _debug


      deque<int> dq; /// index
      long long res = inf;
      for (int x = (n << 1) - 1; x >= 0; x--) {
        int this_start = x + m;
        int this_stop = x + n - l;
        while (!dq.empty() && dq.front() > this_stop)
          dq.pop_front();

        if (this_start < (n << 1)) {
          while (!dq.empty() && cost_L[dq.back()] >= cost_L[this_start])
            dq.pop_back();
          dq.push_back(this_start);
        }

        if (!dq.empty()) {
          res = min(res, cost_M[x] + cost_L[dq.front()]);
        }

        #if _debug == 1
        debug(this_start, this_stop);
        debug(res);
        cerr << "dq: at" << x << endl;
        for (int index : dq) cerr << index << ' ';
        newline;
        newline;
        #endif // _debug

      }

      cout << res << '\n';
    }
  }
} full;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("CYCLE.INP", "r", stdin);
  freopen("CYCLE.OUT", "w", stdout);

  cin >> t;

//  return brute.solve(), 0;
//  return subtask1.solve(), 0;

  return full.solve(), 0;

}
