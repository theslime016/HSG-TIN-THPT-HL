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

const int maxn = 1e5 + 5;
const int maxval = 3005;
const long long mod = 1e9 + 7;

long long fenwick[maxval][maxval];

void update(int r, int c, long long val) {
  for (int i = r; i < maxval; i += i & -i) {
    for (int j = c; j < maxval; j += j & -j) {
      fenwick[i][j] = (fenwick[i][j] + val) % mod;
    }
  }
}

long long fetch(int r, int c) {
  long long res = 0;
  for (int i = r; i > 0; i -= i & -i) {
    for (int j = c; j > 0; j -= j & -j) {
      res = (res + fenwick[i][j]) % mod;
    }
  }
  return res;
}

int h, w;
int n;

pair<int, int> A[maxn];

const int maxfact = maxn << 1;
long long fact[maxfact];
long long rfact[maxfact];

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

long long dp[maxval];

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  fact[0] = 1;
  for (int exp = 1; exp < maxfact; exp++) {
    fact[exp] = (fact[exp - 1] * exp) % mod;
  }
  rfact[maxfact - 1] = binary_exp(fact[maxfact - 1], mod - 2);
  for (int exp = maxfact - 2; exp >= 0; exp--) {
    rfact[exp] = (rfact[exp + 1] * (exp + 1)) % mod;
  }

  cin >> h >> w;
  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> A[i].first >> A[i].second;
  }

  sort(A + 1, A + n + 1);

  auto make = [&](long long a, long long b) {
    if (a + b < 0)
      return 0LL;
    long long res = fact[a + b];
    res = (res * rfact[a]) % mod;
    res = (res * rfact[b]) % mod;
    return res;
  };

  A[n + 1] = {h, w};

  dp[0] = 0;

  for (int i = 1; i <= n + 1; i++) {
    long long x = A[i].first;
    long long y = A[i].second;
    dp[i] = make(x - 1, y - 1);
    for (int j = i - 1; j > 0; j--) {
      if (A[j].first <= x && A[j].second <= y) {
        long long dx = x - A[j].first;
        long long dy = y - A[j].second;
        long long other = dp[j] * make(dx, dy) % mod;
        dp[i] = ((dp[i] - other)%mod + mod)%mod;
      }
    }
  }

  cout << dp[n + 1];

}
