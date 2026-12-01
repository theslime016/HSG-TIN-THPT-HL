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

const int maxn = 1e6 + 5;
const long long mod = 998244353;

int n, k;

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

long long fact[maxn];
long long inv_fact[maxn];

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  fact[0] = 1;
  for (int i = 1; i < maxn; i++) {
    fact[i] = (fact[i - 1] * i) % mod;
  }

  inv_fact[maxn - 1] = binary_exp(fact[maxn - 1], mod - 2);
  for (int i = maxn - 2; i >= 0; i--) {
    inv_fact[i] = (inv_fact[i + 1] * (i + 1)) % mod;
  }

  auto get_comb = [](long long n, long long k) {
    long long res = fact[n];
    res = (res * inv_fact[k]) % mod;
    res = (res * inv_fact[n - k]) % mod;
    return res;
  };

  int t;
  cin >> t;
  while (t--) {
    cin >> n >> k;
    long long res = 0;

    for (int c = 1; c <= k; c++) {
      long long m = n - 2 * k + c;
      long long inv_m = binary_exp(m, mod - 2);

      long long local = fact[n];

      local = (local * get_comb(k, c)) % mod;
      local = (local * get_comb(n - k, k - c)) % mod;
      local = (local * fact[k]) % mod;
      local = (local * fact[n - k]) % mod;

      long long exp_val = m;
      exp_val = (exp_val * c) % mod;
      exp_val = (exp_val * (m - c)) % mod;
      exp_val = (exp_val * inv_m) % mod;
      exp_val = (exp_val * inv_m) % mod;

      local = (local * exp_val) % mod;
      res = (res + local) % mod;
    }
    cout << res << '\n';
  }

  /**
  Mot cach dien dat khac cua "huong dan chon phan tu"
  -> Xep theo A truoc, lay top K, roi tiep tuc xep dang sau theo B, lay top K cua phan nay
  -> Lam tuong tu voi B

  -> Voi mot element x nam trong Top K cua A thi chac chan duoc chon boi Method 1 va nam trong N - K top con lai cua B
  -> Neu x cung nam trong top K cua B thi duoc chon
  -> Neu x chi nam trong N - K top con lai cua B thi vi x nam trong top K cua A nen top cua x trong N - K top B chac chan <= top trong A (K) -> x luon duoc chon
  -> Tuong tu voi B
  -> Neu la mot element nam trong top K thi luon duoc chon

  Goi Top K cua A la A1 va B la B1
  Con Top N - K lan luot la A2 va B2

  Vay ket qua la so element x vua khong nam trong Top K A vua khong nam trong Top K B nhung lai nam trong top K cua N - K A va khong nam trong top K cua N - K B (tuc la khong nam trong A1 va B1): Goi tap cand cho x nay la T
  -> T = S - A1 - B1 + A1(giao)B1 + ???
   T = S - A1(hop)B1 + ???
  (S la tap hoan vi 1->N ban dau)

  Gia su A1(hop)B1 co c element -> trong 2K Top cua A va B co c element bi trung -> thuc te co 2K - c unique
  -> |T| = N - (2K - c)
   |T| = N - 2K + c

  Trong Method 1 A2, can lay them K element voi Best Top trong B, trong Best Top nay co the co 1 it tu B1 va 1 it tu B2
  Lay 1 it tu B1: B1\A1: size = K - c (unique nam trong Top K B)
  Lay 1 it tu |T| = N - 2K + c

  Chi tieu la lay K element trong do B1\A1 luon duoc chon (chung minh tren) -> Slot con lai de lay trong Best Top T la: K - (K - c) = c


  Trong Method 2 B2, cung can lay them K element voi Best Top trong A nhung khong duoc lay trung voi A2
  -> Lam tuong tu voi A2 thi ta can lay them c element voi Best Top T

  -----
  A1(giao)B1 = c
  |T| = N - 2K + c = m

  So cach de tao ra A1(giao)B1 = c:
  - Co dinh A: 1
  - Lay c element cua A1 cho sang B1: C(K, c)
  - Lay K - c element cua A2 cho sang B1: C(N - K, K - c)
  - Tron ngau nhien B1: K!
  - Tron ngau nhien B2: (N - K)!
  -> KQ: C(K, c) * C(N - K, K - c) * K! * (N - K)!

  Xac suat de x duoc chon trong Method 1 A2: c / m
  Xac suet de x khong duoc chon trong Method 2 B2: (m - c) / m
  -> Xac suat de x thoa man duoc chon trong Method 1 A2 va Method 2 B2 la: c * (m - c) / m ^ 2

  -> Ky vong cua ham f voi A1(giao)B1 = c la:
  E[f | c] = m * c * (m - c) / m^2

  -> Tong toan bo f(P, Q) = N! * Tong c tu 0 -> K cua:
  C(K, c) * C(N - K, K - c) * K! * (N - K)! * E[f | c]
  **/

}
