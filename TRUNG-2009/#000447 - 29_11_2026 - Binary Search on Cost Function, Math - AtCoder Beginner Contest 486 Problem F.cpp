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
const long long inf = 1e18;

int n;
long long m;

pair<long long, long long> A[maxn];

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  int t;
  cin >> t;
  while (t--) {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
      cin >> A[i].first >> A[i].second;
    }

    sort(A + 1, A + n + 1);

    long long res = n;

    vector<pair<long long, long long>> empty_range;
    /// start - stop (value)

    vector<pair<long long, long long>> cost_range;
    /// start - stop (cost)

    empty_range.push_back({A[n].first + 1, inf});

    for (int i = n; i >= 1; i--) {
      long long value = A[i].first;
      long long cnt = A[i].second;

      if (i + 1 <= n) {
        long long len = A[i + 1].first - value - 1;
        if (len > 0)
          empty_range.push_back({value + 1, A[i + 1].first - 1});
      }

      while (cnt > 1) {
        long long start = empty_range.back().first;
        long long stop = empty_range.back().second;
        empty_range.pop_back();

        long long select = min(stop - start + 1, cnt - 1);
        long long start_cost = start - value;
        long long stop_cost = (start - value) + (select - 1);

        cost_range.push_back({start_cost, stop_cost});

        if (start + select <= stop)
          empty_range.push_back({start + select, stop});

        cnt -= select;
      }
    }

    if (cost_range.empty()) {
      cout << res << '\n';
      continue;
    }

    sort(cost_range.begin(), cost_range.end());

    auto check = [&](const long long max_cost)
    -> pair<long long, long long> {
      long long rem_op = m;
      long long total_select = 0;
      for (const auto& x : cost_range) {
        if (x.first <= max_cost) {
          long long h = min(max_cost, x.second);
          long long select = h - x.first + 1;
          long long sum = x.first + h;

          if (sum <= 2LL * rem_op / select) {
            rem_op -= sum * select / 2LL;
            total_select += select;
          } else {
            return {-1, -1};
          }
        }
      }
      return {total_select, rem_op};
    };

    long long l = 0, r = inf;
    for (long long d = r - l; d > 0; d >>= 1) {
      while (l + d <= r && check(l + d).first != -1)
        l += d;
    }

    pair<long long, long long> local = check(l);
    res += local.first;

    long long rem_op = local.second;
    long long max_cost = l + 1;
    for (const auto& x : cost_range) {
      if (x.first <= max_cost && max_cost <= x.second) {
        if (rem_op >= max_cost) {
          rem_op -= max_cost;
          res++;
        }
      }
    }

    cout << res << '\n';
  }

}
