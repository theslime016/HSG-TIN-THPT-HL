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

const int maxn = 4e5 + 5;
int n, m;
int A[maxn], B[maxn];

struct BRUTE { /// SUBTASK 1
  int P[maxn];
  int T[maxn];
  void solve() {
    sort(A + 1, A + n + 1);

    vector<int> S(n + 1);
    iota(S.begin(), S.end(), 0);

    do {
      for (int i = 1; i <= n; i++) {
        T[i] = (A[i] + B[S[i]])%m;
      }

      sort(T + 1, T + n + 1, greater<int>());
      for (int i = 1; i <= n; i++) {
        if (P[i] < T[i]) {
          swap(P, T);
          break;
        } else if (P[i] > T[i]) {
          break;
        } else if (P[i] == T[i]) {
          continue;
        }
      }
    } while (next_permutation(S.begin() + 1, S.end()));

    for (int i = 1; i <= n; i++) {
      cout << P[i] << ' ';
    }
  }

  bool is_subtask() {
    return n <= 6;
  }
} brute;

struct SUB { /// SUBTASK ?
  int P[maxn];
  int T[maxn];
  /// del A - B

  void solve() {
    sort(A + 1, A + n + 1);
    sort(B + 1, B + n + 1);

    vector<int> res;
    res.reserve(n);

    for (int i = n; i >= 1; i--) {
      int tar = m - A[i] - 1;
      int ptr = upper_bound(B + 1, B + n + 1, tar) - B - 1;

      for (int j = ptr; j >= 1; j--) {
        if (T[j]) continue;
        P[i] = j;
        T[j] = i;

        res.push_back(A[i] + B[j]);
        break;
      }
    }

    int bptr = n;
    for (int i = n; i >= 1; i--) {
      if (!P[i]) {
        for (int j = bptr; j >= 1; j--, bptr--) {
          if (!T[j]) {
            res.push_back((A[i] + B[j])%m);
            P[i] = j;
            T[j] = i;
            break;
          }
        }
      }
    }

    sort(res.begin(), res.end(), greater<int>());
    for (int x : res) cout << x << ' ';
  }

} SUB;

struct FULL {
  int P[maxn];

  map<int, int> mp;

  void solve() {
    sort(A + 1, A + n + 1);
    sort(B + 1, B + n + 1);

    for (int i = 1; i <= n; i++) {
      mp[ B[i] ]++;
    }

    vector<int> res;
    res.reserve(n);

    for (int i = n; i >= 1; i--) {
      int tar = m - A[i] - 1;
      auto it = mp.upper_bound(tar);

      if (it != mp.begin()) {
        it--;
        P[i] = 1;
        res.push_back(A[i] + it->first);
        it->second--;
        if (it->second == 0) mp.erase(it);
      }
    }

    for (int i = n; i >= 1; i--) {
      if (!P[i]) {
        auto it = mp.end();
        it--;

        P[i] = it->first;
        res.push_back((A[i] + it->first)%m);

        it->second--;
        if (it->second == 0) mp.erase(it);
      }
    }

    sort(res.begin(), res.end(), greater<int>());
    for (int x : res) cout << x << ' ';
  }
} full;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("GSTHEMAN.INP", "r", stdin);
  freopen("GSTHEMAN.OUT", "w", stdout);

  cin >> n >> m;
  for (int i = 1; i <= n; i++) cin >> A[i];
  for (int i = 1; i <= n; i++) cin >> B[i];

//  return brute.solve(), 0;
//  return sub.solve(), 0;
  return full.solve(), 0;
}
