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
int R[100];

int A[maxn];
string TX[maxn];
string T[maxn];

struct QUERY {
  int type; /// 1: RANK - 2: SWAP
  char x, y;
  int val;
} Q[maxn];

struct BRUTE { /// SUBTASK 1
  int S[maxn];
  int get_cnt[maxn];

  bool cmp(const string& A, const string& B) {
    for (int i = 0; i < min(A.size(), B.size()); i++) {
      int ra = R[A[i]];
      int rb = R[B[i]];
      if (ra < rb) return true;
      if (ra == rb) continue;
      if (ra > rb) return false;
    }
    return A.size() < B.size();
  }

  void rebuild() {
    sort(S + 1, S + n + 1, [&](const int x, const int y) {
      return cmp(T[x], T[y]);
    });

    int cnt = 0;
    for (int i = 1; i <= n; i++) {
      if (i > 1 && S[i] != S[i - 1]) {
        cnt++;
      }
      get_cnt[S[i]] = cnt;
    }
  }

  void solve() {
    iota(S + 1, S + n + 1, 1);

    int rcnt = 0;
    for (char c : P) {
      R[c] = ++rcnt;
    }

    for (int i = 1; i <= n; i++) {
      T[i] = T[A[i]] + TX[i];
    }

    int ok = 0;
    for (int i = 1; i <= q; i++) {
      if (Q[i].type == 1) { /// rank
        if (!ok) {
          rebuild();
          ok = 1;
        }
        cout << get_cnt[Q[i].val] << '\n';
      } else if (Q[i].type == 2) {
        ok = 0;
        swap(R[ Q[i].x ], R[ Q[i].y ]);
      }
    }

  }

  bool is_subtask() {
    if (n > 100 || q > 100) return false;
    for (int i = 1; i <= n; i++) {
      if (T[i].size() > 10) return false;
    }
    return true;
  }
} brute;

struct SUB5 {
  static const int maxnode = 1e6 + 5;
  int trie[maxnode][30];
  int cnt[maxnode]; /// end at index
  int trie_cnt = 0;

  void add_trie(const string& X) {
    int index = 0;
    for (char c : X) {
      if (trie[index][c - '0'] == 0) {
        trie[index][c - '0'] = ++trie_cnt;
      }
      index = trie[index][c - '0'];
      cnt[index]++;
    }
  }

  int get_res[maxn];
  int make(const string& X) {
    int index = 0;
    int res = 0;
    for (char c : X) {
      int pindex = R[c] - 1;
      for (char nxt = pindex + 1; nxt < P.size(); nxt++) {
        int other = trie[index][P[nxt] - '0'];
        res += cnt[other];
      }
      index = trie[index][c - '0'];
    }
    res += cnt[index];
    return res;
  }

  void solve() {
    for (int i = 1; i <= n; i++) {
      T[i] = T[ A[i] ] + TX[i];
    }

    int rcnt = 0;
    for (char c : P) {
      R[c] = ++rcnt;
    }

    for (int i = 1; i <= n; i++) add_trie(T[i]);

    int flag = 1;
    for (int i = 1; i <= n; i++) {
      if (Q[i].type == 2) {
        flag = 0;
        break;
      }
    }

    if (flag) {
      for (int i = 1; i <= n; i++) get_res[i] = n - make(T[i]);
    }

    for (int i = 1; i <= n; i++) {
      if (Q[i].type == 1) {
        if (flag) cout << get_res[ Q[i].val ] << ' ';
        else cout << n - make(T[ Q[i].val ]) << '\n';
      } else if (Q[i].type == 2) {
        char a = Q[i].x, b = Q[i].y;
        swap(P[R[a] - 1], P[R[b] - 1]);
        swap(R[a], R[b]);
      }
    }
  }
} sub5;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("DISORDER.INP", "r", stdin);
  freopen("DISORDER.OUT", "w", stdout);

  cin >> n >> q;
  cin >> P;

  for (int i = 1; i <= n; i++) {
    cin >> A[i];
  }

  for (int i = 1; i <= n; i++) {
    cin >> TX[i];
  }

  string type;
  for (int i = 1; i <= q; i++) {
    cin >> type;
    if (type == "RANK") {
      Q[i].type = 1;
      cin >> Q[i].val;
    } else if (type == "SWAP") {
      Q[i].type = 2;
      cin >> Q[i].x >> Q[i].y;
    }
  }

  if (brute.is_subtask())
    return brute.solve(), 0;

  return sub5.solve(), 0;

}
