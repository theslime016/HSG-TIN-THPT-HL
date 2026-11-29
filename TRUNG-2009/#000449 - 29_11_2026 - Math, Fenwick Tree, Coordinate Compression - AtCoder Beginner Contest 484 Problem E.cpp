#include <bits/stdc++.h>
using namespace std;

#define _debug 0

#if _debug == 1
void logout() {cerr << endl;}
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

int n;
long long left_bound, right_bound;

long long fenwick[maxn];

void update(int index, long long val) {
  for (; index < maxn; index += index & -index) {
    fenwick[index] += val;
  }
}

long long fetch(int index) {
  long long res = 0;
  for (; index > 0; index -= index & -index) {
    res += fenwick[index];
  }
  return res;
}

long long pref[maxn];

int main() {
  cin.tie(0)->sync_with_stdio(0);

  #if _debug == 1
  freopen("input.inp", "r", stdin);

  #elif _debug == 2
  freopen("input.inp", "r", stdin);

  #else

  #endif // _debug

  cin >> n >> left_bound >> right_bound;

  vector<long long> comp;
  comp.reserve(n + 1);
  comp.push_back(0);
  for (int i = 1; i <= n; i++) {
    cin >> pref[i];
    pref[i] += pref[i - 1];
    comp.push_back(pref[i]);
  }

  sort(comp.begin(), comp.end());
  comp.erase(unique(comp.begin(), comp.end()), comp.end());

  auto fnd = [&](const long long val) {
    return upper_bound(comp.begin(), comp.end(), val) - comp.begin();
  };

  update(fnd(0), 1);

  long long res = 0;
  for (int i = 1; i <= n; i++) {
    int up = fnd(pref[i] - left_bound);
    int down = fnd(pref[i] - right_bound - 1);

    res += fetch(up) - fetch(down);
    update(fnd(pref[i]), 1);
  }

  cout << res;

}
