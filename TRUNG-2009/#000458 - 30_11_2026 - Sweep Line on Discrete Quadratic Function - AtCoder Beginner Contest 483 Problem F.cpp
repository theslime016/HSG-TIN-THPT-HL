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

int n, q;

pair<int, int> input[maxn];
struct TASK {
  int a, b;
  int cnt;
};
vector<TASK> task;

long long diff[maxn];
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
      if (last == input[i])
        cnt++;
      else {
        if (cnt != 0 && last.second != 1)
          task.push_back({last.first, last.second, cnt});
        last = input[i];
        cnt = 1;
      }
    }
    if (cnt != 0 && last.second != 1)
      task.push_back({last.first, last.second, cnt});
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
      if (x + 1 < maxn) diff[x + 1] += start_value;
    }
  }

  /// pref - intergal
  query_res[0] = current;
  for (int i = 1; i < maxn; i++) {
    diff[i] += diff[i-1];
    current += diff[i];
    query_res[i] = current;
  }

  cin >> q;
  while (q--) {
    int x;
    cin >> x;
    cout << query_res[x] << '\n';
  }

}
