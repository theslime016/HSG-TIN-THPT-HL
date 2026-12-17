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

const long long mod = 1e9 + 22071997;
const int maxn = 5e5 + 5;

int n, q;
string op[maxn]; /// 1 = XOR (^), 2 = OR(|), 3 = AND (&)
long long C[maxn];

struct QUERY {
  string type; /// 1 = OPT (change op), 2 = VAL (change C), 3 = GET
  int l, r;
  long long val;
  string new_op;
} Q[maxn];

long long make_op(long long a, const string& p, long long b) {
  if (p == "XOR") return (a ^ b) % mod;
  else if (p == "OR") return (a | b) % mod;
  return (a & b) % mod;
}

int get_op_id(const string& p) {
  if (p == "XOR") return 1;
  else if (p == "OR") return 2;
  return 3;
}

struct BRUTE { /// SUBTASK 1
  void solve() {
    for (int j = 1; j <= q; j++) {
      int l = Q[j].l;
      int r = Q[j].r;
      if (Q[j].type == "OPT") {
        for (int i = l; i <= r; i++) {
          op[i] = Q[j].new_op;
        }
      } else if (Q[j].type == "VAL") {
        for (int i = l; i <= r; i++) {
          C[i] = Q[j].val;
        }
      } else {
        long long res = Q[j].val;
        for (int i = l; i <= r; i++) {
          res = make_op(res, op[i], C[i]);
        }
        cout << res << '\n';
      }
    }
  }

  bool is_subtask() {
    return n <= 5000 && q <= 5000;
  }
} brute;

struct SUB56 { /// SUB56

  struct NODE {
    string op;
    long long val;
    long long only[4];
    int xor_cnt;
  } segment[maxn << 2];
  QUERY lazy[maxn << 2];

  NODE merge_node(const NODE& a, const NODE& b) {
    NODE res;
    res.op = a.op;
    res.val = make_op(a.val, b.op, b.val);
    res.only[1] = make_op(a.val, "XOR", b.val);
    res.only[2] = make_op(a.val, "OR", b.val);
    res.only[3] = make_op(a.val, "AND", b.val);
    res.xor_cnt = a.xor_cnt + b.xor_cnt;
    return res;
  }

  void build(int index, int l, int r) {
    if (l == r) {
      segment[index].op = op[l];
      segment[index].val = C[l];
      segment[index].only[1] = segment[index].only[2] = segment[index].only[3] = C[l];
      segment[index].xor_cnt = get_op_id(op[l]) == 1;
      lazy[index].type = "NONE";
      return;
    }

    int mid = l + ((r - l) >> 1);
    build(index << 1, l, mid);
    build(index << 1 | 1, mid + 1, r);
    segment[index] = merge_node(segment[index << 1], segment[index << 1 | 1]);
    lazy[index].type = "NONE";
  }

  void apply(int index, int l, int r, const QUERY& q) {
    if (q.type == "OPT") {
      segment[index].val = segment[index].only[get_op_id(q.new_op)];
      segment[index].op = q.new_op;
      segment[index].xor_cnt = q.new_op == "XOR" ? (r - l + 1) : 0;
      lazy[index] = q;
    } else if (q.type == "VAL") {
      int s = segment[index].xor_cnt - (segment[index].op == "XOR");
      if (s%2 == 1) {
        segment[index].val = 0;
      } else {
        segment[index].val = q.val;
      }

      segment[index].only[1] = (r - l)%2 == 1 ? 0 : q.val;
      segment[index].only[2] = segment[index].only[3] = q.val;
      lazy[index] = q;
    }
  }

  void push_down(int index, int l, int r) {
    if (l == r) return;
    if (lazy[index].type == "NONE") return;

    int mid = l + ((r - l) >> 1);
    apply(index << 1, l, mid, lazy[index]);
    apply(index << 1 | 1, mid + 1, r, lazy[index]);
    lazy[index].type = "NONE";
  }

  void update(int index, int l, int r, int ql, int qr, const QUERY& q) {
    if (l > qr || r < ql) return;
    if (l >= ql && r <= qr) {
      apply(index, l, r, q);
      return;
    }

    push_down(index, l, r);

    int mid = l + ((r - l) >> 1);
    update(index << 1, l, mid, ql, qr, q);
    update(index << 1 | 1, mid + 1, r, ql, qr, q);
    segment[index] = merge_node(segment[index << 1], segment[index << 1 | 1]);
  }

  void fetch(int index, int l, int r, int ql, int qr, long long& res) {
    if (l > qr || r < ql) {
      return;
    }
    if (l >= ql && r <= qr) {
      res = make_op(res, segment[index].op, segment[index].val);
      return;
    }

    push_down(index, l, r);

    int mid = l + ((r - l) >> 1);
    fetch(index << 1, l, mid, ql, qr, res);
    fetch(index << 1 | 1, mid + 1, r, ql, qr, res);
  }

  void travel(int index, int l, int r) {
    int mid = l + ((r - l) >> 1);

    push_down(index, l, r);

    if (l != r) travel(index << 1, l, mid);

    #if _debug == 1
    debug(index, l, r);
    debug(segment[index].op);
    debug(segment[index].val);
    debug(segment[index].only[1], segment[index].only[2], segment[index].only[3]);
    debug(segment[index].xor_cnt);
    cerr << endl;
    cerr << endl;
    cerr << endl;
    #endif // _debug

    if (l != r) travel(index << 1 | 1, mid + 1, r);
  }

  void solve() {
    build(1, 1, n);

    for (int i = 1; i <= q; i++) {
      if (Q[i].type == "GET") {
        long long res = Q[i].val;
        fetch(1, 1, n, Q[i].l, Q[i].r, res);
        cout << res << '\n';
      } else {
        update(1, 1, n, Q[i].l, Q[i].r, Q[i]);
      }
    }
  }

  bool is_subtask() {
    for (int i = 1; i < n; i++) {
      if (op[i] != op[i + 1]) return false;
    }

    for (int i = 1; i <= q; i++) {
      if (Q[i].type == "OPT") return false;
    }
    return true;
  }

} sub56;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("XORORAND.INP", "r", stdin);
  freopen("XORORAND.OUT", "w", stdout);

  cin >> n >> q;
  string temp;
  for (int i = 1; i <= n; i++) {
    cin >> op[i];
  }

  for (int i = 1; i <= n; i++) {
    cin >> C[i];
  }

  for (int i = 1; i <= q; i++) {
    cin >> Q[i].type >> Q[i].l >> Q[i].r;
    if (Q[i].type == "OPT") {
      cin >> Q[i].new_op;
    } else {
      cin >> Q[i].val;
    }
  }

  if (sub56.is_subtask())
    return sub56.solve(), 0;

  return brute.solve(), 0;

}
