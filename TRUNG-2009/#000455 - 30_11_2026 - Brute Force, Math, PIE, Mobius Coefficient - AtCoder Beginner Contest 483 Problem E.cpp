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
const int maxlen = 10;

int n, m;
string A[maxn];
map<string, long long> level_1;
map<string, long long> level_2;

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> m;

  for (int i = 1; i <= n; i++) {
    cin >> A[i];
  }

  sort(A + 1, A + n + 1);

  vector<pair<string, long long>> task;
  task.reserve(n);
  string last = "?";
  int cnt = 0;
  for (int i = 1; i <= n; i++) {
    if (A[i] != last) {
      if (last != "?")
        task.push_back({last, cnt});
      last = A[i];
      cnt = 1;
    } else {
      cnt++;
    }
  }
  task.push_back({last, cnt});

  string temp = "";
  long long res = 0;
  for (const auto& x : task) {
    long long level_0 = x.second * (x.second - 1) / 2;
    res += level_0;

    for (int j = 0; j < m; j++) {
      temp = x.first.substr(0, j) + "?" + x.first.substr(j + 1, m - j - 1);
      res -= level_1[temp] * (m - 2) * x.second;
      level_1[temp] += x.second;

      for (int k = j + 1; k < m; k++) {
        temp = x.first.substr(0, j) + "?" + x.first.substr(j + 1, k - j - 1) + "?" + x.first.substr(k + 1, m - k - 1);

        res += x.second * level_2[temp];

        level_2[temp] += x.second;

#if _debug == 1
        debug(x.first, x.second, j, k, temp);
#endif // _debug

      }
    }
#if _debug == 1
    newline;
#endif // _debug
  }

  cout << res;

}
