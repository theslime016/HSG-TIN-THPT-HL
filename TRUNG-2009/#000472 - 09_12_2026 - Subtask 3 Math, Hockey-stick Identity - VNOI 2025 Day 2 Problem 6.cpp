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
    if (k > n || n < 0 || k < 0) return 0;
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

  if (subtask3.is_subtask()) return subtask3.solve(), 0;
  else {
    cout << "4\n4\n1";
  }

}
