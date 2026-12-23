#include <bits/stdc++.h>
#include <cassert>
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

const int maxn = 2e5 + 5;
const long long inf = 1e18;

int n, m;

vector<pair<int, long long>> to_end[maxn]; /// r: l - value

const int padding = 262144;
const int maxlog = 18;
long long segment[maxn << 2]; /// dp max, op+
long long lazy[maxn << 2];

void build() {
  for (int i = 0; i < (maxn << 2); i++) {
    segment[i] = -inf;
  }
}

void push_down(int index) {
  for (int root = 1, len = maxlog - 1; root < padding; root <<= 1, len--) {
    int parent = (root << 1) | (index >> len);
    int rindex = parent >> 1;

    if (!lazy[rindex]) continue;

    if (segment[parent] != -inf) {
      segment[parent] = segment[parent] + lazy[rindex];
      lazy[parent] += lazy[rindex];
    }

    if (segment[parent ^ 1] != -inf) {
      segment[parent ^ 1] = segment[parent ^ 1] + lazy[rindex];
      lazy[parent ^ 1] += lazy[rindex];
    }


    lazy[rindex] = 0;
  }
}

void push_up(int index) {
  for (index >>= 1; index > 0; index >>= 1) {
    segment[index] = max(segment[index << 1], segment[index << 1 | 1]);
  }
}

void set_value(int index, long long val) {
  index += padding;
  push_down(index);
  segment[index] = val;
  push_up(index);
}

void add_range(int l, int r, long long val) {
  int s = padding + l - 1;
  int t = padding + r + 1;

  int os = s;
  int ot = t;

  push_down(s);
  push_down(t);

  for (; s ^ t ^ 1; s >>= 1, t >>= 1) {

    if ((~s & 1) && segment[s ^ 1] != -inf) {
      segment[s ^ 1] += val;
      lazy[s ^ 1] += val;
    }

    if ((t & 1) && segment[t ^ 1] != -inf) {
      segment[t ^ 1] += val;
      lazy[t ^ 1] += val;
    }
  }

  push_up(os);
  push_up(ot);
}

long long fetch(int l, int r) {
  int s = padding + l - 1;
  int t = padding + r + 1;
  push_down(s);
  push_down(t);

  long long res = -inf;
  for (; s ^ t ^ 1; s >>= 1, t >>= 1) {
    if (~s & 1) res = max(res, segment[s ^ 1]);
    if (t & 1) res = max(res, segment[t ^ 1]);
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

  cin >> n >> m;
  for (int i = 1; i <= m; i++) {
    int l, r;
    long long val;
    cin >> l >> r >> val;
    to_end[r].push_back({l, val});
  }
  build();
  set_value(1, 0);
  for (int i = 2; i <= n + 1; i++) {
    long long val = fetch(1, i - 1);
    set_value(i, val);
    int r = i - 1;
    for (const auto& x : to_end[r]) {
      int l = x.first;
      long long v = x.second;

      add_range(l + 1, r + 1, v);
    }
  }
  cout << fetch(1, n + 1);
}
