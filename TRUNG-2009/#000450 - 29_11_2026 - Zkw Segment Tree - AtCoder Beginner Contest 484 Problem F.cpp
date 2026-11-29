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

const int maxn = 3e5 + 5;
const int maxnode = maxn << 2;
const int padding = 524288;
const int inf = 1e9;

int n, q;

struct NODE {
  int flag;
  int value;

  friend NODE make_merge(const NODE& a, const NODE& b) {
    NODE res;
    if (a.value == -1 || b.value == -1) {
      res.flag = a.flag && b.flag;
      res.value = (a.value == -1) ? b.value : a.value;
      return res;
    }

    if (a.flag && b.flag && a.value == b.value) {
      res.flag = 1;
      res.value = a.value;
    } else {
      res.flag = 0;
      res.value = inf;
    }
    return res;
  }

} segment[maxnode];

void update(int index, int val) {
  index += padding;
  segment[index].value = val;

  for (index >>= 1; index > 0; index >>= 1) {
    segment[index] = make_merge(segment[index << 1], segment[index << 1 | 1]);
  }
}

NODE fetch(int l, int r) {
  int s = padding + l - 1;
  int t = padding + r + 1;

  NODE res = {1, -1};
  for (; s ^ t ^ 1; s >>= 1, t >>= 1) {
    if (~s & 1) res = make_merge(res, segment[s ^ 1]);
    if (t & 1) res = make_merge(res, segment[t ^ 1]);
  }

  return res;
}

int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> q;
  for (int i = 1; i <= n; i++) {
    cin >> segment[padding + i].value;
    segment[padding + i].flag = 1;
  }

  for (int i = padding - 1; i > 0; i--) {
    segment[i] = make_merge(segment[i << 1], segment[i << 1 | 1]);
  }

  while (q--) {
    int type;
    cin >> type;
    if (type == 1) {
      int index;
      int value;
      cin >> index >> value;
      update(index, value);
    } else if (type == 2) {
      int l, r;
      cin >> l >> r;
      NODE res = fetch(l, r);
      if (res.flag && res.value != inf) {
        cout << "Yes";
      } else {
        cout << "No";
      }
      cout << '\n';
    }
  }

}
