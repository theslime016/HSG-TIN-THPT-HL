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

const int maxn = 1e5 + 5;
int n, q;

int W[maxn];
int S[maxn];

struct QUERY {
  int type;
  long long m, k, t;
} Q[maxn];

struct SUB1 { /// SUBTASK 1
  long long pref[maxn];
  void solve() {
    sort(W + 1, W + n + 1);
    for (int i = 1; i <= n; i++) pref[i] = W[i] + pref[i - 1];
    for (int i = 1; i <= q; i++) {
      if (Q[i].type == 1) {
        if (Q[i].k * Q[i].t > n) {
          cout << 0 << '\n';
          continue;
        }

        long long total = pref[ Q[i].k * Q[i].t ];
        cout << (total <= Q[i].m) << '\n';
      } else {
        int l = 0, r = n / Q[i].k + 1;
        for (int d = r - l; d > 0; d >>= 1) {
          while (l + d < r && pref[(l + d) * Q[i].k] <= Q[i].m) l += d;
        }
        cout << l << '\n';
      }
    }
  }

  bool is_subtask() {
    for (int i = 1; i <= n; i++) if (S[i] != 1) return false;
    return true;
  }
} sub1;

struct SUB23 { /// SUBTASK 2, 3
  vector<pair<long long, int>> wait[maxn]; /// query m - index
  long long get_res[maxn];
  void make(long long k) {
    multimap<int, int> mp;
    for (int i = 1; i <= n; i++) mp.insert({W[i], S[i]});

    long long last = 0;
    long long bought = 0;
    int l = 0;
    while (mp.size() >= k && wait[k].size()) {
      auto it = mp.begin();
      long long total = 0;
      long long min_val = 1e8;
      for (int j = 1; j <= k && it != mp.end(); j++, it++) {
        total += it->first;
        min_val = min(min_val, (long long)it->second);
      }

      for (; l < wait[k].size();) {
        long long rem = wait[k][l].first - last;
        int index = wait[k][l].second;

        long long can_buy = rem / total;
        if (can_buy <= min_val) {
          get_res[index] = bought + can_buy;
          l++;
        } else {
          break;
        }
      }

      last += total * min_val;
      bought += min_val;

      it = mp.begin();
      for (int j = 1; j <= k && it != mp.end(); j++) {
        it->second -= min_val;
        if (it->second == 0) {
          it = mp.erase(it);
        } else {
          it++;
        }
      }
    }

    for (; l < wait[k].size(); l++) get_res[wait[k][l].second] = bought;
  }

  void solve() {
    for (int i = 1; i <= q; i++) {
      if (Q[i].k > n) get_res[i] = 0;
      else wait[ Q[i].k ].push_back({Q[i].m, i});
    }
    for (int k = 1; k <= n; k++) {
      sort(wait[k].begin(), wait[k].end());
      if (wait[k].size()) make(k);
    }

    for (int i = 1; i <= q; i++) {
      long long res = get_res[i];
      if (Q[i].type == 1) cout << (res >= Q[i].t) << '\n';
      else cout << res << '\n';
    }
  }

  bool is_subtask() {
    return n <= 1000 && q <= 1000;
  }
} sub23;

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  freopen("GIFT.INP", "r", stdin);
  freopen("GIFT.OUT", "w", stdout);

  cin >> n >> q;
  for (int i = 1; i <= n; i++) cin >> W[i];
  for (int i = 1; i <= n; i++) cin >> S[i];

  for (int i = 1; i <= q; i++) {
    cin >> Q[i].type;
    if (Q[i].type == 1) {
      cin >> Q[i].m >> Q[i].k >> Q[i].t;
    } else {
      cin >> Q[i].m >> Q[i].k;
    }
  }

  if (sub1.is_subtask())
    return sub1.solve(), 0;

  return sub23.solve(), 0;
}
