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

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  const long long mod = 998'244'353;

  int a, b;
  cin >> a >> b;
  long long k;
  cin >> k;
  if (__gcd(a, 10) != 1) {
    cout << -1;
    return 0;
  }

  auto fnd_d0 = [](long long x) {
    if (__gcd(x, 10LL) != 1)
      return -1;
    long long current = 1;
    for (int d = 1; ; d++) {
      current = current * 10 % x;
      if (current == 1)
        return d;
    }
  };

  long long da = fnd_d0(a);
  long long db = fnd_d0(b);

  auto binary_exp = [&](long long base, long long exp) {
    long long res = 1;
    while (exp > 0) {
      if (exp & 1) {
        res = (res * base) % mod;
      }
      base = (base * base) % mod;
      exp >>= 1;
    }
    return res;
  };

  if (db == -1) {
    long long res = ((binary_exp(binary_exp(10, k), da) - 1)%mod + mod)%mod;
    cout << res;
    return 0;
  }

  long long m = db / __gcd(da, db);
  if (m == 1) {
    cout << -1;
    return 0;
  }

  long long l = 0, r = LLONG_MAX;

  auto check = [&](long long x) {
    return x - (x / m) < k;
  };

  for (long long d = r - l; d > 0; d >>= 1) {
    while (l + d <= r && check(l + d))
      l += d;
  }

  l++;

  long long res = ((binary_exp(binary_exp(10, l), da) - 1)%mod + mod)%mod;
  cout << res;

}
