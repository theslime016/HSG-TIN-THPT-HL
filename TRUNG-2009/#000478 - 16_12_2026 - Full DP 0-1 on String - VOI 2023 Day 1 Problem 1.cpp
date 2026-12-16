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

string S;

struct BRUTE { /// SUBTASk 1
  string T;
  string L;
  long long res = 1e18;

  void check() {
    long long cnt = 0;
    for (int i = 0; i < T.size(); i++) {
      int flag = 1;
      for (int j = i + 1; j < T.size(); j++) {
        if (T[j] != T[i])
          flag = 0;

        if (!flag)
          cnt++;
      }
    }

    if (cnt < res) {
      res = cnt;
    }
  }

  void make_dfs(int index) {
    if (index == S.size()) {
      check();
      return;
    }

    if (S[index] == '?') {
      for (char c : {
             'A', 'T', 'G', 'X'
           }) {
        T.push_back(c);
        make_dfs(index + 1);
        T.pop_back();
      }
    } else {
      T.push_back(S[index]);
      make_dfs(index + 1);
      T.pop_back();
    }
  }

  void solve() {
    make_dfs(0);
    cout << res;
  }

  bool is_subtask() {
    return S.size() <= 10;
  }

} brute;

struct FULL { /// FULL
  static const int maxn = 1e6 + 5;

  vector<pair<char, int>> task;

  void solve() {
    task.reserve(maxn << 1);
    for (char c : S) {
      if (task.size() && task.back().first == c)
        task.back().second++;
      else if (task.size() >= 2 && task.back().first == '?' && task[ (int)task.size() - 2 ].first == c) {
        task[ (int)task.size() - 2 ].second += task.back().second + 1;
        task.pop_back();
      } else {
        if (task.size() && task.back().first != '?' && c != '?')
          task.push_back({'?', 0});
        task.push_back({c, 1});
      }
    }

    auto make = [](long long len) {
      return len * (len + 1) / 2;
    };

    int l = 0, r = (int)task.size() - 1;
    if (task.size() >= 2 && task[l].first == '?') {
      task[l + 1].second += task[l].second;
      l++;
    }

    if (task.size() >= 2 && task[r].first == '?') {
      task[r - 1].second += task[r].second;
      r--;
    }

    /// task: c - c - c - c - c
    /// - = ?

    long long dp0 = 0, dp1 = -1e18;
    for (int i = l; i <= r; i += 2) {
      long long len = task[i].second;

      long long left = (i - 1 >= l ? task[i - 1].second : 0);
      long long right = (i + 1 <= r ? task[i + 1].second : 0);

      long long ndp0 = max(dp0 + make(len + right), dp1 + make(len + left + right));

      long long ndp1 = max(dp0 + make(len), dp1 + make(len + left));

      dp0 = ndp0;
      dp1 = ndp1;
    }

    cout << make(S.size()) - dp0;
  }
} full;


int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("ADN.INP", "r", stdin);
  freopen("ADN.OUT", "w", stdout);

  cin >> S;

//  return brute.solve(), 0;
  return full.solve(), 0;

}
