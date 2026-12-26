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
  int index;
} Q[maxn];

struct SUB1 { /// SUBTASK 1
  long long pref[maxn];
  void solve() {
    sort(W + 1, W + n + 1);
    for (int i = 1; i <= n; i++)
      pref[i] = W[i] + pref[i - 1];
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
          while (l + d < r && pref[(l + d) * Q[i].k] <= Q[i].m)
            l += d;
        }
        cout << l << '\n';
      }
    }
  }

  bool is_subtask() {
    for (int i = 1; i <= n; i++)
      if (S[i] != 1)
        return false;
    return true;
  }
} sub1;

struct SUB23 {
  static const long long inf = 1e18;
  pair<long long, long long> A[maxn];

  long long maxbuy = 0;
  long long get_cost(long long k, long long tar) {
    long long buy = k * tar;

    if (k > n || buy > maxbuy) {
      return inf;
    }

    long long cost = 0;
    for (int i = 1; i <= n && buy > 0; i++) {
      long long select = min({A[i].second, tar, buy});
      buy -= select;
      cost += select * A[i].first;
    }
    return buy == 0 ? cost : inf;
  }

  void build() {
    for (int i = 1; i <= n; i++) {
      A[i] = {W[i], S[i]};
      maxbuy += S[i];
    }

    sort(A + 1, A + n + 1);
  }

  void solve() {
    build();
    for (int i = 1; i <= q; i++) {
      if (Q[i].k > n || Q[i].k * Q[i].t > maxbuy) {
        cout << 0 << '\n';
        continue;
      }

      long long budget = Q[i].m;
      if (Q[i].type == 1) {
        long long cost = get_cost(Q[i].k, Q[i].t);
        cout << (cost <= budget) << '\n';
      } else {
        long long l = 0;
        long long r = maxbuy / Q[i].k + 1;

        for (long long d = r - l; d > 0; d >>= 1) {
          while (l + d <= r && get_cost(Q[i].k, l + d) <= budget)
            l += d;
        }
        cout << l << '\n';
      }
    }

  }

  bool is_subtask() {
    return n <= 1000 && q <= 1000;
  }
} sub23;

struct SUB4 : SUB23 { /// SUBTASK 4
  static const int maxlog = 20;
  struct NODE {
    long long sum1;
    long long cost1;
    long long cnt2;
    long long base2;
  };

  int get_index[maxn];
  NODE fenwick[maxn];

  void update(int index, long long a1, long long a2, long long b1, long long b2) {
    for (; index < maxn; index += index & -index) {
      fenwick[index].sum1 += a1;
      fenwick[index].cost1 += a2;
      fenwick[index].cnt2 += b1;
      fenwick[index].base2 += b2;
    }
  }

  long long query_res[maxn];

  void solve() {
    build();

    for (int i = 1; i <= n; i++) {
      fenwick[i].cnt2 += 1;
      fenwick[i].base2 += A[i].first;
      int other = i + (i & -i);
      if (other <= n) {
        fenwick[other].cnt2 += fenwick[i].cnt2;
        fenwick[other].base2 += fenwick[i].base2;
      }
    }

    auto check = [&](long long budget, long long k, long long tar) {
      int index = 0;
      long long buy = k * tar;
      if (k > n || buy > maxbuy)
        return false;

      long long cnt = 0;
      long long cost = 0;
      for (int exp = maxlog - 1; exp >= 0; exp--) {
        int other = index | (1 << exp);
        if (other > n)
          continue;

        long long new_cnt = cnt + fenwick[other].sum1 + fenwick[other].cnt2 * tar;
        long long new_cost = cost + fenwick[other].cost1 + fenwick[other].base2 * tar;
        if (new_cnt < buy && new_cost < budget) {
          cnt = new_cnt;
          cost = new_cost;
          index = other;
        }

      }

      if (index == n) return false;

      buy -= cnt;
      budget -= cost;
      long long new_cost = buy * A[index + 1].first;

      return new_cost <= budget;
    };

    sort(Q + 1, Q + q + 1, [&](const QUERY& a, const QUERY& b) {
      return a.t < b.t;
    });

    iota(get_index + 1, get_index + n + 1, 1);
    sort(get_index + 1, get_index + n + 1, [&](const int i, const int j) {
      return A[i].second < A[j].second;
    });

    int wptr = 1;
    for (int i = 1; i <= q; i++) {
      for (; wptr <= n; wptr++) {
        int index = get_index[wptr];
        if (A[index].second <= Q[i].t) {
          long long cost = 1LL * A[index].first * A[index].second;
          update(index, A[index].second, cost, -1, -A[index].first);
        } else {
          break;
        }
      }

      if (Q[i].k > n || Q[i].k * Q[i].t > maxbuy) {
        query_res[Q[i].index] = 0;
        continue;
      }

      long long budget = Q[i].m;
      if (Q[i].type == 1) {
        query_res[Q[i].index] = check(Q[i].m, Q[i].k, Q[i].t);
      } else {
        long long l = 0;
        long long r = maxbuy / Q[i].k + 1;

        for (long long d = r - l; d > 0; d >>= 1) {
          while (l + d <= r && get_cost(Q[i].k, l + d) <= budget)
            l += d;
        }
        query_res[Q[i].index] = l;
      }
    }

    for (int i = 1; i <= q; i++) {
      cout << query_res[i] << '\n';
    }

  }
} sub4;

int main() {
  ios::sync_with_stdio(0);
  cin.tie(0);

  freopen("GIFT.INP", "r", stdin);
  freopen("GIFT.OUT", "w", stdout);

  cin >> n >> q;
  for (int i = 1; i <= n; i++)
    cin >> W[i];
  for (int i = 1; i <= n; i++)
    cin >> S[i];

  for (int i = 1; i <= q; i++) {
    cin >> Q[i].type;
    if (Q[i].type == 1) {
      cin >> Q[i].m >> Q[i].k >> Q[i].t;
    } else {
      cin >> Q[i].m >> Q[i].k;
    }
    Q[i].index = i;
  }
  if (sub1.is_subtask())
    return sub1.solve(), 0;

  if (sub23.is_subtask())
    return sub23.solve(), 0;

  return sub4.solve(), 0;
}
