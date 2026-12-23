#include <bits/stdc++.h>
using namespace std;

/**
Bài 3. TUYẾN ĐƯỜNG DỰ PHÒNG
Mạng lưới giao thông phục vụ vận chuyển hàng hóa liên tuyến được biểu diễn bằng một đơn đồ thị vô hướng gồm N nút giao thông (đánh số từ 1 đến N) và M đường hai chiều (đánh số từ 1 đến M; không có cạnh khuyên và không có hai cạnh nối cùng một cặp đỉnh). Đoạn đường thứ i nối hai nút ui, vi và có thời gian di chuyển là wi (cạnh lặp trùng). Nút 1 là kho đầu phối trung tâm, nút N là điểm tập nhận hàng.
Trung tâm điều hành cần mô phỏng Q kịch bản giả định độc lập. Ở kịch bản thứ j, chỉ riêng đoạn đường có chỉ số ej thay đổi trạng thái (tất cả M – 1 đoạn đường còn lại giữ nguyên thời gian ban đầu), và sau khi kết thúc kịch bản j, đoạn ej lại được khôi phục về trạng thái gốc:
• Nếu w'j = –1: đoạn đường ej bị sạt lở hoàn toàn (tạm thời bị xóa khỏi đồ thị).
• Nếu w'j ≥ 1: thời gian di chuyển trên đoạn đường ej được thay thành w'j (trọng số ban đầu w(ej)).
Yêu cầu: Với mỗi kịch bản j = 1, 2, ..., Q, hãy tính thời gian di chuyển ngắn nhất từ nút 1 đến nút N. Nếu hai nút không liên thông trong kịch bản đó, in ra -1.
Dữ liệu vào (BACKUP.INP):
• Dòng đầu tiên chứa 3 số nguyên N, M, Q (2 ≤ N ≤ 2×10^5; 1 ≤ M ≤ 2×10^5; 1 ≤ Q ≤ 2×10^5).
• M dòng tiếp theo, dòng thứ i chứa 3 số nguyên ui, vi, wi (1 ≤ ui, vi ≤ N, ui ≠ vi; 1 ≤ wi ≤ 10^9).
• Q dòng cuối, dòng thứ j chứa 2 số nguyên ej, w'j (1 ≤ ej ≤ M; w'j = –1 hoặc 1 ≤ w'j ≤ 10^9).
Kết quả ra (BACKUP.OUT):
• Gồm Q dòng, dòng thứ j ghi một số nguyên là thời gian di chuyển ngắn nhất từ 1 đến N trong kịch bản thứ j, hoặc -1 nếu không tồn tại đường đi.
Ví dụ:
+------------+-------------+---------------------------------------------------------------------------------------------------+
| BACKUP.INP | BACKUP.OUT  | GIẢI THÍCH                                                                                        |
+------------+-------------+---------------------------------------------------------------------------------------------------+
| 4 3 3      | -1          | Đồ thị là một đường thẳng (cây). Đóng cạnh 2 làm mất liên thông (–1); đổi cạnh 2 thành 10 cho      |
| 1 2 5      | 21          | 5+10+6 = 21; đổi cạnh 1 thành 2 cho 2+4+6 = 12.                                                   |
| 2 3 4      | 12          |                                                                                                   |
| 3 4 6      |             |                                                                                                   |
| 2 -1       |             |                                                                                                   |
| 2 10       |             |                                                                                                   |
| 1 2        |             |                                                                                                   |
+------------+-------------+---------------------------------------------------------------------------------------------------+
| 6 8 5      | 7           | Đường đi gốc ngắn nhất: 1→2→3→6 (độ dài 6).                                                       |
| 1 2 2      | 7           | • KB1 (đóng 2–3): 1→4→3→6 = 7.                                                                    |
| 2 3 2      | 5           | • KB2 (2–3 thành 10): vòng 1→4→3→6 = 7.                                                           |
| 3 6 2      | 7           | • KB3 (1–4 giảm còn 1): 1→4→3→6 = 5.                                                              |
| 1 4 3      | 6           | • KB4 (đóng 1–2): 1→4→3→6 = 7.                                                                    |
| 4 5 1      |             | • KB5 (5–6 còn 2): min(6, 1→4→5→6 = 6) = 6.                                                       |
| 5 6 4      |             |                                                                                                   |
| 2 5 3      |             |                                                                                                   |
| 3 4 2      |             |                                                                                                   |
| 2 -1       |             |                                                                                                   |
| 2 10       |             |                                                                                                   |
| 4 1        |             |                                                                                                   |
| 1 -1       |             |                                                                                                   |
| 6 2        |             |                                                                                                   |
+------------+-------------+---------------------------------------------------------------------------------------------------+
Ràng buộc:
+---------+-------+------------------------------------------------------------+
| Subtask | Điểm  | Ràng buộc bổ sung                                          |
+---------+-------+------------------------------------------------------------+
|    1    | 1,2   | N ≤ 200; M ≤ 500; Q ≤ 500                                  |
|    2    | 1,2   | M = N – 1 (đồ thị là cây); N, Q ≤ 2×10^5                   |
|    3    | 1,2   | Mọi truy vấn thỏa mãn 1 ≤ w'j ≤ w(ej) (chỉ giảm trọng số cạnh) |
|    4    | 2,4   | Không có ràng buộc thêm                                    |
+---------+-------+------------------------------------------------------------+
------------------------------------ HẾT ------------------------------------
**/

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

int n, m, q;

struct EDGE {
  int a, b;
  long long w;
} edge[maxn];
vector<int> adj[maxn]; /// edge_index

struct QUERY {
  int e;
  long long w;
} Q[maxn];

int get_index(int index, int other) {
  int x = edge[index].a == other ? edge[index].b : edge[index].a;
  return x;
}

struct BRUTE { /// SUBTASK 1
  long long dist[maxn];

  void make_dijkstra(int start, int del, long long* dist) {
    for (int i = 1; i <= n; i++)
      dist[i] = inf;

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq; /// vertex_index
    pq.push({0, start});
    dist[start] = 0;
    while (!pq.empty()) {
      long long d = pq.top().first;
      int index = pq.top().second;
      pq.pop();

      if (dist[index] < d)
        continue;

      for (int e : adj[index]) {
        if (e == del)
          continue;
        int x = get_index(e, index);
        long long nd = d + edge[e].w;
        if (dist[x] > nd) {
          dist[x] = nd;
          pq.push({nd, x});
        }
      }
    }
  }

  void solve() {
    for (int i = 1; i <= q; i++) {
      int del = 0;
      long long oval = edge[Q[i].e].w;
      if (Q[i].w == -1) {
        del = Q[i].e;
      } else {
        edge[Q[i].e].w = Q[i].w;
      }

      make_dijkstra(1, del, dist);

      edge[Q[i].e].w = oval;

      if (dist[n] == inf) {
        cout << -1 << '\n';
      } else {
        cout << dist[n] << '\n';
      }


    }
  }

  bool is_subtask() {
    if (n > 200)
      return false;
    if (m > 500)
      return false;
    if (q > 500)
      return false;
    return true;
  }

} brute;

struct SUB2 { /// SUBTASK 2
  int onpath[maxn]; /// edge
  long long total = 0;

  int make_tree(int index, int parent) {
    int flag = (index == n);

    for (int e : adj[index]) {
      int x = get_index(e, index);
      if (x == parent)
        continue;

      int cflag = make_tree(x, index);
      if (cflag) {
        total += edge[e].w;
        onpath[e] = 1;
      }
      flag |= cflag;
    }

    return flag;
  }

  void solve() {
    if (!make_tree(1, 0)) {
      for (int i = 1; i <= q; i++) {
        cout << -1 << '\n';
      }
      return;
    }
    for (int i = 1; i <= q; i++) {
      int index = Q[i].e;
      if (Q[i].w == -1) {
        if (onpath[index])
          cout << -1 << '\n';
        else
          cout << total << '\n';
      } else {
        long long res = total;
        if (onpath[index]) {
          res -= edge[index].w;
          res += Q[i].w;
        }
        cout << res << '\n';
      }
    }
  }

  bool is_subtask() {
    return m == n - 1;
  }

} sub2;

struct SUB3 : BRUTE { /// SUBTASK 3
  long long rdist[maxn];

  void solve() {
    make_dijkstra(1, 0, dist);
    make_dijkstra(n, 0, rdist);

    long long norm = dist[n];

    if (norm == inf) {
      for (int i = 1; i <= q; i++) {
        cout << -1 << '\n';
      }
      return;
    }

    for (int i = 1; i <= q; i++) {
      int edge_index = Q[i].e;
      long long new_val = Q[i].w;

      int a = edge[edge_index].a;
      int b = edge[edge_index].b;

      long long left = dist[a] + rdist[b];
      long long right = dist[b] + rdist[a];

      long long res = min(left, right) + new_val;
      cout << min(res, norm) << '\n';
    }
  }

  bool is_subtask() {
    for (int i = 1; i <= q; i++) {
      int ok = Q[i].w >= 1 && Q[i].w <= edge[Q[i].e].w;
      if (!ok)
        return false;
    }
    return true;
  }
} sub3;

struct FULL : SUB3 { /// FULL
  int tag[maxn];
  int on_path[maxn];

  vector<long long> add[maxn], rem[maxn];
  /// addd/rem at time

  long long bypass[maxn]; /// edge

  void solve() {
    make_dijkstra(1, 0, dist);
    make_dijkstra(n, 0, rdist);

    long long norm = dist[n];

    if (norm == inf) {
      for (int i = 1; i <= q; i++) {
        cout << -1 << '\n';
      }
      return;
    }

    int timer = 0;
    tag[1] = ++timer;

    vector<int> cand;
    cand.reserve(n);
    cand.push_back(1);

    for (int x = 1; x != n; ) {
      for (int e : adj[x]) {
        int other = get_index(e, x);
        if (dist[x] + rdist[other] + edge[e].w == norm) {
          on_path[e] = 1;
          tag[other] = ++timer;
          x = other;
          cand.push_back(other);
          break;
        }
      }
    }

    for (int x : cand) {
      deque<int> dq; /// vertex_index
      dq.push_back(x);
      while (!dq.empty()) {
        int index = dq.front();
        dq.pop_front();

        for (int e : adj[index]) {
          if (on_path[e])
            continue;
          int other = get_index(e, index);
          if (tag[other])
            continue;
          if (dist[index] + edge[e].w != dist[other])
            continue;

          tag[other] = tag[x];
          dq.push_back(other);
        }
      }
    }

    #if _debug == 1
    cerr << "tag: ";
    for (int i = 1; i <= n; i++) cerr << tag[i] << ' ';
    cerr << endl;
    #endif // _debug

    for (int i = 1; i <= m; i++) {
      int a = edge[i].a;
      int b = edge[i].b;
      if (tag[a] > tag[b]) {
        swap(edge[i].a, edge[i].b);
        swap(a, b);
      }
      if (tag[a] == tag[b])
        continue;
      if (on_path[i])
        continue;

      long long val = dist[a] + edge[i].w + rdist[b];
      #if _debug == 1
      debug(a, b);
      debug(tag[a], tag[b]);
      debug(val);
      cerr << endl;
      #endif // _debug
      add[tag[a]].push_back(val);
      rem[tag[b]].push_back(val);
    }

#if _debug == 1
    debug(timer);
    cerr << "cand: ";
    for (int x : cand)
      cerr << x << ' ';
    cerr << endl;
    cerr << endl;

    for (int t = 1; t <= timer; t++) {
      cerr << "at " << t << endl;
      cerr << "add: ";
      for (long long v : add[t])
        cerr << v << ' ';
      cerr << endl;
      cerr << "rem: ";
      for (long long v : rem[t])
        cerr << v << ' ';
      cerr << endl;
      cerr << endl;
    }
#endif // _debug

    multiset<long long> ms; /// value
    for (int t = 1; t <= timer; t++) {
      for (long long v : add[t])
        ms.insert(v);
      for (long long v : rem[t])
        ms.erase(ms.find(v));

      bypass[t] = !ms.empty() ? *ms.begin() : inf;
    }

    for (int i = 1; i <= q; i++) {
      int e = Q[i].e;
      if (Q[i].w == -1) {
        if (!on_path[e])
          cout << norm << '\n';
        else
          cout << (bypass[tag[edge[e].a]] != inf ? bypass[edge[e].a] : -1) << '\n';
      } else {
        if (dist[edge[e].a] == inf) {
          cout << norm << '\n';
          continue;
        }

        int a = edge[e].a;
        int b = edge[e].b;

        long long val = min(dist[a] + rdist[b], dist[b] + rdist[a]) + Q[i].w;
        long long other = bypass[tag[edge[e].a]];

        #if _debug == 1
        debug(e, edge[i].a, edge[i].b);
        debug(edge[i].w, Q[i].w);
        debug(val, other);
        cerr << endl;
        #endif // _debug

        if (on_path[e])
          cout << min(other, val) << '\n';
        else
          cout << min(norm, val) << '\n';
      }
    }

  }
} full;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("BACKUP.INP", "r", stdin);
  freopen("BACKUP.OUT", "w", stdout);

  cin >> n >> m >> q;
  for (int i = 1; i <= m; i++) {
    int a, b;
    long long w;
    cin >> a >> b >> w;
    adj[a].push_back(i);
    adj[b].push_back(i);
    edge[i] = {a, b, w};
  }

  for (int i = 1; i <= q; i++) {
    cin >> Q[i].e >> Q[i].w;
  }

  return full.solve(), 0;

  if (sub2.is_subtask())
    return sub2.solve(), 0;

  if (sub3.is_subtask())
    return sub3.solve(), 0;

  return brute.solve(), 0;

}
