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

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
long long rnd(long long l, long long r) {
  return uniform_int_distribution<long long>(l, r)(rng);
}

const int maxn = 2e5 + 5;

int n, q;
int A[maxn];
int Q[maxn];

struct BRUTE { /// SUBTASK 1
  int check(int l, int r) {
    for (int i = l, j = r; i <= r && j >= l; i++, j--) {
      if (A[i] != A[j]) return 1;
    }
    return 0;
  }

  void solve() {
    int del = Q[1];
    long long up = 0;
    for (int i = 1; i < del; i++) {
      for (int j = i + 1; j < del; j++) {
        up += check(i, j);
      }
    }

    long long down = 0;
    for (int i = del + 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) {
        down += check(i, j);
      }
    }

    long long res = max(up, down);
    cout << res;
  }

  bool is_subtask() {
    return q == 1 && n <= 200;
  }

} brute;

struct SUB23 { /// SUBTASK 2, 3
  static const long long mod1 = 1e9 + 7;
  static const long long mod2 = 1e9 + 9;
  long long base = rnd(1000, 5000);
  long long tag1[maxn], tag2[maxn];
  long long pow1[maxn], pow2[maxn];

  void make_hash(long long* tag, long long* pow, const long long mod) {
    tag[0] = 0;
    pow[0] = 1;
    for (int i = 1; i <= n; i++) {
      tag[i] = ((tag[i - 1] * base)%mod + A[i])%mod;
      pow[i] = (pow[i - 1] * base)%mod;
    }
  }

  long long get_hash_from(int l, int r, long long* tag, long long* pow, const long long mod) {
    long long right = tag[r] % mod;
    long long left = (tag[l - 1] * pow[r - l + 1])%mod;
    return ((right - left)%mod + mod)%mod;
  }

//  long long shift(long long h, int from, int to, long long* pow, const long long mod) {
//    int diff = from - to;
//    return (h * pow[diff]) % mod;
//  }
//  pair<long long, long long> shift_hash(pair<long long, long long> h, int from, int to) {
//    long long a = shift(h.first, from, to, pow1, mod1);
//    long long b = shift(h.second, from, to, pow2, mod2);
//    return make_pair(a, b);
//  }

  pair<long long, long long> get_hash(int l, int r) {
    long long a = get_hash_from(l, r, tag1, pow1, mod1);
    long long b = get_hash_from(l, r, tag2, pow2, mod2);
    return make_pair(a, b);
  }

  int check(int l, int r) {
    int len = r - l + 1;
    int mid = l + (len >> 1) - 1;
    int left, right;
    if (len%2 == 0) {
      left = mid;
      right = mid + 1;
    } else {
      left = mid;
      right = mid + 2;
    }

    int diff = right - l;

    pair<long long, long long> pa = get_hash(l, left);
    pair<long long, long long> pb = get_hash(right, r);
//
//    #if _debug == 1
//    debug(l, r);
//    debug(mid);
//    debug(left, right);
//    debug(pa.first, pa.second);
//    debug(pb.first, pb.second);
//    #endif // _debug

    return pa == pb;
  }

  void solve() {
    make_hash(tag1, pow1, mod1);
    make_hash(tag2, pow2, mod2);

    #if _debug == 1
    for (int i = 0; i <= n; i++) {
      debug(i, tag1[i], pow1[i]);
    }
    #endif // _debug

    int del = Q[1];
    long long up = 0;
    for (int i = 1; i < del; i++) {
      for (int j = i + 1; j < del; j++) {
        up++;
        int flag = check(i, j);
        up -= flag;
      }
    }

    long long down = 0;
    for (int i = del + 1; i <= n; i++) {
      for (int j = i + 1; j <= n; j++) {
        down++;
        int flag = check(i, j);
        down -= flag;

        #if _debug == 1
        debug(down, i, j, flag);
        #endif // _debug
      }
    }

    long long res = max(up, down);
    cout << res;
  }

  bool is_subtask() {
    return q == 1;
  }
} sub23;


int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("TET.INP", "r", stdin);
  freopen("TET.OUT", "w", stdout);

  cin >> n >> q;
  for (int i = 1; i <= n; i++) cin >> A[i];
  for (int i = 1; i <= q; i++) cin >> Q[i];

  return sub23.solve(), 0;

//  if (brute.is_subtask())
//    return brute.solve(), 0;

}
