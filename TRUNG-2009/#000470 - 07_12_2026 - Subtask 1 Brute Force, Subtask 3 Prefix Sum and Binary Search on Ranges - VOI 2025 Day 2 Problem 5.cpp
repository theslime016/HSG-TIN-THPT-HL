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

const int maxq = 5e5 + 5;
int q;

struct QUERY {
  int type;
  long long a, b;
} query[maxq];

struct SUBTASK1 { /// SUBTASK 1
  static const int maxk = 250'000;

  void solve() {
    vector<int> B;
    int A = 1;

    B.reserve(maxk);
    B.push_back(0);

    for (int i = 1; i <= q; i++) {
      if (query[i].type == 1) {
        int x = query[i].a;
        int k = query[i].b;

        for (int j = 0; j < B.size(); j++) {
          if (B[j] == x) {
            B.insert(B.begin() + j + 1, k, 0);
            iota(B.begin() + j + 1, B.begin() + j + k + 1, A);
            A += k;
            break;
          }
        }
      } else if (query[i].type == 2) {
        int y = query[i].a;
        int h = query[i].b;

        for (int j = 0; j < B.size(); j++) {
          if (B[j] == y) {
            B.erase(B.begin() + j + 1, B.begin() + j + h + 1);
            break;
          }
        }
      } else if (query[i].type == 3) {
        int l = query[i].a;
        int r = query[i].b;

        long long sum = 0;
        for (int j = l - 1; j <= r - 1; j++) {
          sum += B[j];
        }

        cout << sum << '\n';
      }
    }
  }

  bool is_subtask() {
    if (q > 500)
      return false;

    for (int i = 1; i <= q; i++) {
      if (query[i].type == 1 && query[i].b > 500) {
        return false;
      }
    }
    return true;
  }
} subtask1;

struct SUBTASK3 { /// SUBTASK 3
  static const int maxn = (maxq << 1);
  static const int inf = 1e9 + 7;

  long long pref[maxn];
  int cnt[maxn];

  void solve() {
    int A = 1;
    vector<pair<int, int>> B; /// left - right

    B.reserve(q);
    B.push_back({0, 0});

    auto recalc = [&](int start) {
      for (int j = start; j <= B.size(); j++) {
        long long left = B[j - 1].first;
        long long right = B[j - 1].second;
        long long sum = 1LL * (right - left + 1) * (left + right) / 2;

        pref[j] = pref[j - 1] + sum;
        cnt[j] = cnt[j - 1] + (right - left + 1);
      }
    };

    auto fnd = [&](int val) {
      return lower_bound(cnt + 1, cnt + B.size() + 1, val) - cnt;
    };

    int change = 0;
    for (int i = 1; i <= q; i++) {
      if (query[i].type == 1) {
        change = 1;
        int x = query[i].a;
        int k = query[i].b;

        for (int j = 0; j < B.size(); j++) {
          if (B[j].first <= x && B[j].second >= x) {
            /// [B[j].first, x]
            /// [A, A + k - 1]
            /// [x + 1, B[j].second]

            int left = B[j].first;
            int right = B[j].second;

            B.erase(B.begin() + j);

            B.insert(B.begin() + j, {left, x});
            B.insert(B.begin() + j + 1, {A, A + k - 1});
            if (x + 1 <= right)
              B.insert(B.begin() + j + 2, {x + 1, right});

            A += k;
            break;
          }
        }

      } else if (query[i].type == 3) {
        if (change) {
          recalc(1);
          change = 0;
        }
        long long left = query[i].a;
        long long right = query[i].b;

        long long res = 0;

        int left_cnt = fnd(left - 1);
        int right_cnt = fnd(right);

        if (cnt[left_cnt] == left - 1) {
          res -= pref[left_cnt];
        } else {
          res -= pref[left_cnt - 1];

          long long n = left - 1 - cnt[left_cnt - 1];
          long long sum = n * (B[left_cnt - 1].first * 2 + n - 1) / 2;
          res -= sum;
        }

        if (cnt[right_cnt] == right) {
          res += pref[right_cnt];
        } else {
          res += pref[right_cnt - 1];

          long long n = right - cnt[right_cnt - 1];
          long long sum = n * (B[right_cnt - 1].first * 2 + n - 1) / 2;
          res += sum;
        }

        cout << res << '\n';
      }
    }


  }

  bool is_subtask() {
    int end_op1 = 0;
    for (int i = 1; i <= q; i++) {
      if (query[i].type == 2)
        return false;
      if (query[i].type == 3)
        end_op1 = 1;
      if (query[i].type == 1 && end_op1 == 1) {
        return false;
      }
    }
    return true;
  }

} subtask3;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("TSEQ.INP", "r", stdin);
  freopen("TSEQ.OUT", "w", stdout);

  cin >> q;
  for (int i = 1; i <= q; i++) {
    cin >> query[i].type >> query[i].a >> query[i].b;
  }

  if (subtask3.is_subtask())
    return subtask3.solve(), 0;

  return subtask1.solve(), 0;

}
