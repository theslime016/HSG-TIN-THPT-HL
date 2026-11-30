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
int n, m;

pair<int, int> vote[maxn];
vector<int> other_vote[maxn];

int cnt[maxn];

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> m;
  for (int i = 1; i <= m; i++) {
    cin >> vote[i].first >> vote[i].second;
    other_vote[ vote[i].first ].push_back(vote[i].second);
    cnt[ vote[i].first ]++;
  }

  pair<int, int> best{};
  pair<int, int> best_cnt{};
  for (int i = 1; i <= n; i++) {
    if (cnt[i] > best_cnt.first) {
      best.second = best.first;
      best_cnt.second = best_cnt.first;

      best.first = i;
      best_cnt.first = cnt[i];
    } else if (cnt[i] > best_cnt.second) {
      best.second = i;
      best_cnt.second = cnt[i];
    }
  }

  for (int i = 1; i <= n; i++) {
    int current_best = 0;
    int current_best_cnt = 0;

    for (int x : other_vote[i]) {
      cnt[x]++;
      if (x == current_best)
        current_best_cnt = cnt[x];
      else if (cnt[x] > current_best_cnt
      || (cnt[x] == current_best_cnt && x < current_best)) {
        current_best = x;
        current_best_cnt = cnt[x];
      }
    }

    for (int x : other_vote[i]) cnt[x]--;

    if (i != best.first) {
      int ok = best_cnt.first < current_best_cnt
          || (best_cnt.first == current_best_cnt
          && best.first > current_best);
      cout << (ok ? current_best : best.first) << '\n';
    } else {
      int ok = best_cnt.second < current_best_cnt
          || (best_cnt.second == current_best_cnt
          && best.second > current_best);
      cout << (ok ? current_best : best.second) << '\n';
    }
  }

}
