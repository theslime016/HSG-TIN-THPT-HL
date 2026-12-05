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

const int maxn = 2e5 + 5;
const long long mod = 998244353;

int n;

int Q[maxn];

int fenwick[maxn]; /// max index from index -> +inf

void update(int index, int val) {
  for (; index > 0; index -= index & -index) {
    fenwick[index] = max(fenwick[index], val);
  }
}

int fetch(int index) {
  int res = 0;
  for (; index < maxn; index += index & -index) {
    res = max(res, fenwick[index]);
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

  cin >> n;
  for (int i = 1; i <= n; i++) {
    cin >> Q[i];
  }

  long long res = 1;
  vector<int> st = {1};
  for (int i = 2; i <= n; i++) {
    while (!st.empty() && Q[st.back()] < Q[i]) st.pop_back();
    int left = st.empty() ? 0 : st.back();

    long long ways = (i - 1) - max(left, 1) + 1;
    res = res * ways % mod;

    st.push_back(i);
  }
  cout << res;
}
