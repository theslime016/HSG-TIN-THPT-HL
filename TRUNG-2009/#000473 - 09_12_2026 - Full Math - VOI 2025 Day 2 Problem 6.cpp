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
const long long mod = 1e9 + 7;

int n, k, q;

pair<int, int> query[maxn];
int L[maxn];


struct SUBTASK3 { /// SUBTASK 3
  long long binary_exp(long long base, long long exp) {
    long long res = 1;
    while (exp > 0) {
      if (exp & 1) {
        res = (res * base) % mod;
      }
      base = (base * base) % mod;
      exp >>= 1;
    }
    return res;
  }

  static const int maxfact = maxn << 2;

  long long fact[maxfact];
  long long inv_fact[maxfact];

  void make_fact() {
    fact[0] = 1;
    for (long long i = 1; i < maxfact; i++) {
      fact[i] = (fact[i - 1] * i) % mod;
    }
    inv_fact[maxfact - 1] = binary_exp(fact[maxfact - 1], mod - 2);
    for (long long i = maxfact - 2; i >= 0; i--) {
      inv_fact[i] = (inv_fact[i + 1] * (i + 1)) % mod;
    }
  }

  long long get_comb(long long n, long long k) {
    if (k > n || n < 0 || k < 0)
      return 0;
    long long res = 1;
    res = (res * fact[n]) % mod;
    res = (res * inv_fact[k]) % mod;
    res = (res * inv_fact[n - k]) % mod;
    return res;
  }

  void solve() {
    int flag_up = 1;
    int flag_down = 1;
    for (int i = 2; i <= n; i++) {
      if (L[i] != L[i - 1] + 1)
        flag_up = 0;
      if (L[i] != L[i - 1] - 1)
        flag_down = 0;
    }

    make_fact();

    if (flag_up) {
      cout << get_comb(n + k - 1, n) << '\n';
      return;
    }

    if (flag_down) {
      cout << get_comb(n + k - 2, n) << '\n';
      return;
    }

  }

  bool is_subtask() {
    if (q > 0)
      return false;
    if (n == 1)
      return true;

    int flag_up = 1;
    int flag_down = 1;
    for (int i = 2; i <= n; i++) {
      if (L[i] != L[i - 1] + 1)
        flag_up = 0;
      if (L[i] != L[i - 1] - 1)
        flag_down = 0;
    }

    return flag_up || flag_down;
  }
} subtask3;

struct FULL : SUBTASK3 {
  int get_pos[maxn]; /// index in S -> rank in L
  int get_op[maxn]; /// index in S

  long long make_res(int op) {
    /// op< = op
    /// op<= = (n - 1) - op

    return get_comb(n + (k - 1) - op, n);
  }

  int make_op(int index) {
    if (index + 1 > n) return 0;
    if (L[index] - 1 < 0 || L[index + 1] - 1 < 0)
      return 0;
    return get_pos[L[index] - 1] > get_pos[L[index + 1] - 1];
  }

  int total_op = 0;
  void premake() {
    get_pos[0] = 0;
    for (int i = 1; i <= n; i++) {
      get_pos[ L[i] ] = i;
    }

    for (int i = 1; i < n; i++) {
      get_op[L[i]] = make_op(i);
      total_op += get_op[L[i]];
    }

    cout << make_res(total_op) << '\n';
  }

  void solve() {
    make_fact();
    premake();

    vector<int> cand;
    for (int i = 1; i <= q; i++) {
      cand.clear();

      int a = query[i].first;
      int b = query[i].second;
      cand.push_back(a);
      cand.push_back(a - 1);
      cand.push_back(b);
      cand.push_back(b - 1);

      if (L[a] + 1 <= n) {
        cand.push_back(get_pos[L[a] + 1]);
        if (get_pos[L[a] + 1] - 1 > 0)
          cand.push_back(get_pos[L[a] + 1] - 1);
      }

      if (L[b] + 1 <= n) {
        cand.push_back(get_pos[L[b] + 1]);
        if (get_pos[L[b] + 1] - 1 > 0)
          cand.push_back(get_pos[L[b] + 1] - 1);
      }

      swap(get_pos[L[a]], get_pos[L[b]]);
      swap(L[a], L[b]);


      for (int index : cand) {
        total_op -= get_op[L[index]];
        get_op[L[index]] = make_op(index);
        total_op += get_op[L[index]];
      }
      cout << make_res(total_op) << '\n';

      #if _debug == 1
      debug(total_op);
      cerr << "L: " << endl;
      for (int i = 1; i <= n; i++) {
        cerr << L[i] << ' ';
      }
      newline;
      newline;
      #endif // _debug
    }
  }
} full;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("ENCODE.INP", "r", stdin);
  freopen("ENCODE.OUT", "w", stdout);

  cin >> n >> k >> q;
  for (int i = 1; i <= n; i++)
    cin >> L[i];

  for (int i = 1; i <= q; i++) {
    cin >> query[i].first >> query[i].second;
  }

  if (subtask3.is_subtask())
    return subtask3.solve(), 0;

  return full.solve(), 0;

}
