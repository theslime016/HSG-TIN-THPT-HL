#include <bits/stdc++.h>
using namespace std;

#define _debug 0

#if _debug == 1
void logout() {cerr << endl;}
template<typename H, typename... T>
void logout(H h, T... t) {
  cerr << h << ", ";
  logout(t...);
}
#define debug(...) cerr << "[" << #__VA_ARGS__ << "]:" << endl, logout(__VA_ARGS__)

#else
#define debug(...) (void(0))

#endif // _debug

const int maxn = 2e5 + 5;

int n, q;

int A[maxn];
int Q[maxn];

struct BRUTE {
  set<vector<int>> S;
  void make(vector<int> B, int l, int r) {
    reverse(B.begin() + l, B.begin() + r + 1);
    S.insert(B);
  }

  long long get_res(const vector<int>& B) {
    if (B.empty()) return 0;
    S.clear();
    S.insert(B);
    for (int i = 0; i < B.size(); i++) {
      for (int j = i + 1; j < B.size(); j++) {
        make(B, i, j);
      }
    }
    return S.size();
  }

  long long fetch(int l, int r) {
    if (l > r) return 0;
    vector<int> B;
    B.reserve(r - l + 1);
    for (int i = l; i <= r; i++) {
      B.push_back(A[i]);
    }
    return get_res(B);
  }

  void solve() {
    int del = Q[1];
    long long res = 0;
    cout << max(fetch(1, del - 1), fetch(del + 1, n));
  }

  bool is_subtask() {
    return q == 1 && n <= 200;
  }
} brute;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("TET.INP", "r", stdin);
  freopen("TET.OUT", "w", stdout);

  cin >> n >> q;
  for (int i = 1; i <= n; i++) cin >> A[i];
  for (int i = 1; i <= q; i++) cin >> Q[i];

  return brute.solve(), 0;

}
