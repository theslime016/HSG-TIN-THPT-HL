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

const int maxn = 5e5 + 5;
const int S = 700;

int n, q;

pair<int, int> input[maxn];
struct TASK {
  int a, b;
  int cnt;
};
vector<TASK> task;

long long diff[maxn];

vector<pair<int, int>> small_task[S + 1]; /// A - cnt
long long small_drop[S + 1][S + 1];
long long small_res[S + 1][S + 1];
/// b - rem

long long query_res[maxn];

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n;
  for (int i = 1; i <= n; i++)
    cin >> input[i].first >> input[i].second;

  sort(input + 1, input + n + 1);

  {
    pair<int, int> last = {-1, -1};
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
      if (last == input[i]) {
        cnt++;
      } else {
        if (cnt != 0 && last.second != 1) {
          if (last.second > S)
            task.push_back({last.first, last.second, cnt});
          else
            small_task[last.second].push_back({last.first, cnt});
        }
        last = input[i];
        cnt = 1;
      }
    }
    if (cnt != 0 && last.second != 1) {
      if (last.second > S)
        task.push_back({last.first, last.second, cnt});
      else
        small_task[last.second].push_back({last.first, cnt});
    }
  }

  /// make events on f(x)
  long long current = 0;
  for (const auto& t : task) {
    current += 1LL * t.a * t.cnt;
    diff[0] += t.cnt;
    long long stop_value = -1LL * t.b * t.cnt;
    long long start_value = 1LL * t.b * t.cnt;
    for (int x = t.b - t.a; x < maxn; x += t.b) {
      diff[x] += stop_value;
      if (x + 1 < maxn)
        diff[x + 1] += start_value;
    }
  }

  /// pref - intergal
  query_res[0] = current;
  for (int i = 1; i < maxn; i++) {
    diff[i] += diff[i-1];
    current += diff[i];
    query_res[i] = current;
  }

  for (int b = 2; b <= S; b++) {
    if (small_task[b].empty()) continue;
    int total_task = 0;
    for (const auto& t : small_task[b]) {
      int a = t.first;
      int cnt = t.second;
      int x = b - a;
      small_res[b][0] += 1LL * a * cnt;
      small_drop[b][x] += 1LL * b * cnt;
      total_task += cnt;
    }
    for (int r = 1; r < b; r++) {
      small_res[b][r] = small_res[b][r - 1] + total_task - small_drop[b][r];
    }
    for (int x = 0, r = 0; x < maxn; x++) {
      query_res[x] += small_res[b][r];
      if (++r == b) r = 0;
    }
  }

  cin >> q;
  while (q--) {
    int x;
    cin >> x;
    cout << query_res[x] << '\n';
  }

}
