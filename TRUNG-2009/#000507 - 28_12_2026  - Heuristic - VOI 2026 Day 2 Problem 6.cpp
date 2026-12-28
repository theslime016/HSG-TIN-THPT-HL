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

#define debug(...) cerr << "[" << #__VA_ARGS__ << "[:" << endl, logout(__VA_ARGS__)

#else
#define debug(...) (void(0))

#endif // _debug

const long double pi = 3.14159265359;
const long double r = 100;
const int maxn = 1e4 + 5;

int k;
long double A[maxn];
pair<long double, long double> coor[maxn];

long double total;

pair<long double, long double> get_coor(const long double alpha) {
  long double x = r * cos(alpha * pi / 180);
  long double y = r * sin(alpha * pi / 180);

  return make_pair(x, y);
}

long double get_dist(pair<long double, long double> a, pair<long double, long double> b) {
  long double dx = abs(a.first - b.first);
  long double dy = abs(a.second - b.second);
  return hypot(dy, dx);
}

struct DSU {
  long double res;
  int data[maxn];
  int bucket[maxn];

  void reset() {
    res = 0;
    iota(data, data + maxn, 0);
    fill(bucket, bucket + maxn, 1);
  }

  int fnd(int index) {
    if (data[index] == index) return index;
    return data[index] = fnd(data[index]);
  }

  void make_union(int a, int b, long long w) {
    int oa = a;
    int ob = b;

    a = fnd(a);
    b = fnd(b);
    if (a != b) {
      if (bucket[a] > bucket[b]) swap(a, b);
      bucket[a] += bucket[b];
      data[b] = a;
      res += w;
      cout << oa << ' ' << ob << '\n';
    }
  }
} dsu;

struct BRUTE {
  struct EDGE {
    int a, b;
    long double w;

    bool operator<(const EDGE& other) const {
      return w < other.w;
    }
  } edge[maxn];
  void solve() {
    int cnt = 0;
    coor[k + 1] = {0, 0};
    for (int i = 1; i <= k; i++) {
      for (int j = i + 1; j <= k; j++) {
        cnt++;
        edge[cnt] = {i, j, get_dist(coor[i], coor[j])};
      }
    }

    cout << 0 << '\n';

//    cout << 1 << '\n';
//    cout << fixed << setprecision(4) << 0.0 << ' ' << 0.0 << '\n';

    sort(edge + 1, edge + cnt + 1);
    dsu.reset();
    for (int i = 1; i <= cnt; i++) {
      dsu.make_union(edge[i].a, edge[i].b, edge[i].w);
    }
  }
} brute;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("CAMP.INP", "r", stdin);
  freopen("CAMP.OUT", "w", stdout);

  cin >> k;
  for (int i = 1; i <= k; i++)
    cin >> A[i];
  cin >> total;

  for (int i = 1; i <= k; i++) {
    coor[i] = get_coor(A[i]);
  }

  return brute.solve(), 0;

}
