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

const int maxn = 2e5 + 5;
int n, q;

string P;
int R[1000];

int A[maxn];
string S[maxn];

struct QUERY {
  int type; /// 1: RANK - 2: SWAP
  int index;
  char x, y;
} Q[maxn];

struct BRUTE { /// BRUTE
  string T[maxn];


  void pre() {
    for (int i = 1; i <= n; i++) {
      T[i] = T[ A[i] ] + S[i];
    }
  }

  bool cmp(const string& a, const string& b) {
    for (int i = 0; i < min(a.size(), b.size()); i++) {
      int ra = R[ a[i] - 'a' ];
      int rb = R[ b[i] - 'a' ];
      if (ra < rb)
        return true;
      if (ra > rb)
        return false;
    }
    return a.size() < b.size();
  }

  int order[maxn];
  int get_rank[maxn];
  void build() {
    sort(order + 1, order + n + 1, [&](const int i, const int j) {
      return cmp(T[i], T[j]);
    });

    int cnt = 0;
    for (int i = 1; i <= n; i++) {
      if (i > 1)
        cmp(T[order[i - 1]], T[order[i]]) ? (cnt = i - 1) : (cnt);
      get_rank[order[i]] = cnt;
    }
  }

  void solve() {
    pre();

    iota(order, order + n + 1, 0);

//    #if _debug == 1
//    build();
//    for (int i = 1; i <= n; i++) {
//      debug(i, S[i], T[i]);
//    }
//    for (int i = 1; i <= n; i++) {
//      debug(order[i], T[order[i]], get_rank[i]);
//    }
//    #endif // _debug

    int ok = 0;
    for (int i = 1; i <= q; i++) {
      if (Q[i].type == 1) { /// RANK
        if (!ok) {
          build();
          ok = 1;
        }

        cout << get_rank[Q[i].index] << '\n';
      } else {
        swap(R[Q[i].x - 'a'], R[Q[i].y - 'a']);
        ok = 0;
      }
    }
  }

  bool is_subtask() {
    if (n > 100)
      return false;
    if (q > 100)
      return false;

    for (int i = 1; i <= n; i++) {
      if (S[i].size() > 10)
        return false;
    }
    return true;
  }
} brute;

struct SUB2 { /// SUBTASK 2, 3
  static const int maxnode = 1e6 + 5;
  int trie[maxnode][30];
  long long cnt[maxnode];
  int trie_cnt = 0;

  void add_trie(const string& x) {
    int index = 0;
    for (char c : x) {
      if (!trie[index][c - 'a']) {
        trie[index][c - 'a'] = ++trie_cnt;
      }
      index = trie[index][c - 'a'];
      cnt[index]++;
    }
  }

  int fetch(const string& x) {
    int index = 0;
    int res = 0;

    for (char c : x) {
      for (int i = 0; i < P.size(); i++) {
        char d = P[i];
        if (R[d - 'a'] > R[c - 'a']) {
          int other = trie[index][d - 'a'];
          res += cnt[other];
        }
      }

      index = trie[index][c - 'a'];
    }

    return n - (res + cnt[index]);
  }

  void solve() {
    for (int i = 1; i <= n; i++)
      add_trie(S[i]);

    for (int i = 1; i <= q; i++) {
      if (Q[i].type == 1) {
        cout << fetch(S[Q[i].index]) << '\n';
      } else {
        swap(P[R[ Q[i].x - 'a' ] - 1], P[R[ Q[i].y - 'a' ] - 1]);
        swap(R[ Q[i].x - 'a' ], R[ Q[i].y - 'a' ]);
      }
    }

//#if _debug == 1
//    debug(P);
//    sort(S + 1, S + n + 1, [&](const string& a, const string& b) {
//      return brute.cmp(a, b);
//    });
//    for (int i = 1; i <= n; i++) {
//      debug(i, S[i]);
//    }
//#endif // _debug

  }

  bool is_subtask() {
    for (int i = 1; i <= n; i++)
      if (A[i] != 0)
        return false;
    return (n <= 1000 && q <= 1000);
  }
} sub2;

struct SUB3 : SUB2 {
  string str[30];
  int get_rank[30][maxn]; /// rank of index in order of P
  void solve() {
    for (int i = 1; i <= n; i++)
      add_trie(S[i]);

    vector<int> order(P.size());
    iota(order.begin(), order.end(), 0);

    int grank = 0;
    do {
      grank++;
      for (int i = 0; i < P.size(); i++) {
        char c = P[order[i]];
        str[grank].push_back(c);
        R[c - 'a'] = i + 1;
      }

      for (int i = 1; i <= n; i++) {
        get_rank[grank][i] = fetch(S[i]);
      }

    } while (next_permutation(order.begin(), order.end()));
    sort(str + 1, str + grank + 1);

    int rcnt = 0;
    for (char c : P) {
      R[c - 'a'] = ++rcnt;
    }

    for (int i = 1; i <= q; i++) {
      if (Q[i].type == 1) {
        int prank = lower_bound(str + 1, str + grank + 1, P) - str;
        cout << get_rank[prank][Q[i].index] << '\n';
      } else {
        int a = Q[i].x - 'a';
        int b = Q[i].y - 'a';
        swap(P[ R[a] - 1 ], P[ R[b] - 1 ]);
        swap(R[a], R[b]);
      }
    }
  }

  bool is_subtask() {
    for (int i = 1; i <= n; i++)
      if (A[i] != 0)
        return false;
    return n <= 2e4 && P.size() <= 3;
  }
} sub3;


int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("DISORDER.INP", "r", stdin);
  freopen("DISORDER.OUT", "w", stdout);

  cin >> n >> q;
  cin >> P;

  int rcnt = 0;
  for (char c : P) {
    R[c - 'a'] = ++rcnt;
  }

  for (int i = 1; i <= n; i++)
    cin >> A[i];
  for (int i = 1; i <= n; i++)
    cin >> S[i];

  string type;
  for (int i = 1; i <= q; i++) {
    cin >> type;
    if (type == "RANK") {
      Q[i].type = 1;
      cin >> Q[i].index;
    } else {
      Q[i].type = 2;
      cin >> Q[i].x >> Q[i].y;
    }
  }

  if (sub2.is_subtask())
    return sub2.solve(), 0;
  if (sub3.is_subtask())
    return sub3.solve(), 0;

  return brute.solve(), 0;

}
