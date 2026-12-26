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

const int maxn = 700;
const int maxquery = 1e5 + 5;

int n, q;
int x, y;

int A[maxn];
pair<int, int> Q[maxquery]; /// l - r

struct SUB {
  int pref[maxn][3];

  static const int max0 = 7;
  int dist[max0][maxn][maxn]; /// 0 - 1 - 2 (count)

  struct STATE {
    int a, b, c;
  };
  deque<STATE> dq;

  void solve() {
    for (int i = 1; i <= n; i++) {
      for (int j = 0; j < 3; j++) {
        pref[i][j] = pref[i - 1][j];
      }
      pref[i][ A[i] ]++;
    }

    memset(dist, -1, sizeof dist);
    for (int a = 0; a <= min(max0 - 1, n); a++) {
      dist[a][0][0] = 0;
      dq.push_back({a, 0, 0});
    }

    while (!dq.empty()) {
      STATE t = dq.front();
      dq.pop_front();

      for (int x0 = 0; x0 <= min(t.a, x); x0++) {
        for (int x1 = 0; x1 <= min(t.b, x - x0); x1++) {
          int x2 = x - x0 - x1;
          if (x2 < 0)
            break;
          if (x2 > t.c)
            continue;

          int r0 = t.a - x0;
          int r1 = t.b - x1;
          int r2 = t.c - x2;

          for (int y0 = 0; y0 <= min(r0, y); y0++) {
            for (int y1 = 0; y1 <= min(r1, y - y0); y1++) {
              int y2 = y - y0 - y1;
              if (y2 < 0)
                break;
              if (y2 > r2)
                continue;

              /// x = op+ -> rx = op-
              /// y = op- -> ry = op+
              int n0 = t.a - (x0 + y0) + x1 + y2;
              int n1 = t.b - (x1 + y1) + x2 + y0;
              int n2 = t.c - (x2 + y2) + x0 + y1;

              if (n1 + n2 > n)
                continue;

              for (int ptr = min(max0 - 1, n0); ptr <= min(max0 - 1, n - n1 - n2); ptr++) {
                if (dist[ptr][n1][n2] != -1)
                  break;
                dist[ptr][n1][n2] = dist[t.a][t.b][t.c] + 1;
                dq.push_back({ptr, n1, n2});
              }
            }
          }
        }
      }

    }
    for (int i = 1; i <= q; i++) {
      int l = Q[i].first;
      int r = Q[i].second;
      int c0 = min(max0 - 1, pref[r][0] - pref[l - 1][0]);
      int c1 = pref[r][1] - pref[l - 1][1];
      int c2 = pref[r][2] - pref[l - 1][2];

      cout << dist[c0][c1][c2] << '\n';
    }

  }
} sub;


int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("LIGHT.INP", "r", stdin);
  freopen("LIGHT.OUT", "w", stdout);

  cin >> n >> q >> x >> y;
  for (int i = 1; i <= n; i++) {
    cin >> A[i];
  }
  for (int i = 1; i <= q; i++) {
    cin >> Q[i].first >> Q[i].second;
  }

  return sub.solve(), 0;

}
