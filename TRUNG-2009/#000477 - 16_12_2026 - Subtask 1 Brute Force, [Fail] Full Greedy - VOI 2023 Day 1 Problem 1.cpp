#include <bits/stdc++.h>
using namespace std;

#define _debug 1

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
      /// HERE
#if _debug == 1
      L = T;
#endif // _debug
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

  void solve() {
    string P;
    vector<int> cnt;

    cnt.reserve(S.size());

    char last_char = '#';
    int last_cnt = 0;
    int p_ptr = 0;
    for (char c : S) {
      if (c == last_char) {
        last_cnt++;
      } else {
        if (last_cnt != 0) {
          P.push_back(last_char);
          cnt.push_back(last_cnt);
        }
        last_char = c;
        last_cnt = 1;
      }
    }

    P.push_back(last_char);
    cnt.push_back(last_cnt);

    for (int i = 0; i + 2 < (int)P.size(); i++) {
      while (P[i] == P[i + 2] && P[i + 1] == '?') {
        cnt[i] += cnt[i + 1] + cnt[i + 2];
        P.erase(P.begin() + i + 1, P.begin() + i + 3);
        cnt.erase(cnt.begin() + i + 1, cnt.begin() + i + 3);
      }
    }

    vector<int> R; /// index from best -> worst
    R.reserve(P.size());

    for (int i = 0; i < P.size(); i++) {
      if (P[i] != '?')
        R.push_back(i);
    }


    sort(R.begin(), R.end(), [&](const int i, const int j) {
      return cnt[i] > cnt[j];
    });

    vector<bool> mark(P.size(), 0);

    auto check = [&](int index) {
      return index >= 0 && index < P.size() && !mark[index];
    };

    #if _debug == 1
    cerr << P << endl;
    for (int i = 0; i < P.size(); i++) {
      cerr << cnt[i] << ' ';
    }
    #endif // _debug

    long long n = S.size();
    long long res = 1LL * n * (n + 1) / 2;

    for (int index : R) {
      int left = index - 1;
      int right = index + 1;

      if (check(left)) {
        mark[left] = 1;
        cnt[index] += cnt[left];
      }

      if (check(right)) {
        mark[right] = 1;
        cnt[index] += cnt[right];
      }

      long long local = 1LL * cnt[index] * (cnt[index] + 1) / 2;
      res -= local;
    }

    cout << res;
  }
} full;


int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("ADN.INP", "r", stdin);
  freopen("ADN.OUT", "w", stdout);

  cin >> S;

  return brute.solve(), 0;
//  return full.solve(), 0;

}
