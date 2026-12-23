#include <bits/stdc++.h>
using namespace std;

/**
Bài 2. LẮP ĐẶT TRẠM TIẾP SÓNG
Dọc theo tuyến đường tuần tra biên giới tỉnh Lạng Sơn có N cột mốc được đánh số liên tiếp từ 1 đến N. Để duy trì thông tin liên lạc xuyên suốt, ban quản lý có thể chọn lắp đặt trạm tiếp sóng tại một tập con S ⊆ {1, 2, ..., N}. Chi phí lắp đặt một trạm tại cột mốc i là ci (ci ≥ 0). Để không xảy ra khoảng trống mất sóng kéo dài, giả sử có thêm hai trạm cố định ảo nằm tại vị trí 0 và vị trí N + 1. Gọi danh sách tăng dần các vị trí có trạm là 0 = p0 < p1 < p2 < ... < pk < pk+1 = N + 1 (có thể k = 0 nếu S = ∅). Phương án lắp đặt là hợp lệ khi và chỉ khi:
    pt – pt-1 ≤ D với mọi t = 1, 2, ..., k + 1
Ngoài ra, có M đoạn giám sát trọng điểm. Đoạn thứ j phủ từ cột mốc lj đến cột mốc rj (1 ≤ lj ≤ rj ≤ N) và có giá trị thưởng vj (vj > 0). Nếu trong đoạn [lj, rj] được lắp đặt ít nhất một trạm (tức tồn tại i ∈ S sao cho lj ≤ i ≤ rj), ban quản lý thu được giá trị thưởng vj; đúng một lần (hai đoạn trùng nhau về tọa độ vẫn được tính độc lập). Tổng lợi ích ròng của phương án S là:
    Lợi ích(S) = (∑_{đoạn j được phủ vj}) – (∑_{i ∈ S} ci)
Yêu cầu: Hãy tìm giá trị lợi ích ròng lớn nhất có thể đạt được trong mọi phương án lắp đặt hợp lệ (lưu ý giá trị này có thể âm nếu chi phí lắp đặt bắt buộc lớn hơn tổng thưởng).
Dữ liệu vào (RELAY.INP):
• Dòng đầu tiên chứa 3 số nguyên N, M, D (1 ≤ N ≤ 2×10^5; 0 ≤ M ≤ 2×10^5; 1 ≤ D ≤ N + 1).
• Dòng thứ hai chứa N số nguyên c1, c2, ..., cN (0 ≤ ci ≤ 10^9).
• M dòng tiếp theo, dòng thứ j chứa 3 số nguyên lj, rj, vj (1 ≤ lj ≤ rj ≤ N; 1 ≤ vj ≤ 10^9).
Kết quả ra (RELAY.OUT):
• Ghi một số nguyên duy nhất là lợi ích ròng lớn nhất đạt được.
Ví dụ:
+-----------+-----------+-------------------------------------------------------------------------------------------------+
| RELAY.INP | RELAY.OUT | GIẢI THÍCH                                                                                      |
+-----------+-----------+-------------------------------------------------------------------------------------------------+
| 5 4 3     | 13        | Chọn S = {2, 4}. Các khoảng cách 2–0 = 2, 4–2 = 2, 6–4 = 2 đều ≤ 3. Phủ 3 đoạn thưởng 6 + 5 + 7 = 18; |
| 4 2 5 3 6 |           | chi phí 2 + 3 = 5; lợi ích = 18 – 5 = 13.                                                      |
| 1 2 6     |           |                                                                                                 |
| 2 4 5     |           |                                                                                                 |
| 3 3 4     |           |                                                                                                 |
| 4 5 7     |           |                                                                                                 |
+-----------+-----------+-------------------------------------------------------------------------------------------------+
| 4 2 5     | 0         | Ví dụ 1: D = N + 1 = 5 nên được phép không lắp trạm nào (S = ∅), đạt lợi ích 0 (tốt hơn phương án    |
| 10 8 9 7  |           | lắp bất kỳ trạm nào).                                                                           |
| 1 2 5     |           |                                                                                                 |
| 3 4 6     |           |                                                                                                 |
+-----------+-----------+-------------------------------------------------------------------------------------------------+
| 4 0 2     | -3        | Không có đoạn thưởng (M = 0), nhưng phải đảm bảo khoảng cách ≤ 2. Chọn S = {2, 4} với chi phí       |
| 5 1 6 2   |           | 1 + 2 = 3, lợi ích = –3.                                                                        |
+-----------+-----------+-------------------------------------------------------------------------------------------------+
Ràng buộc:
+---------+-------+------------------------------------------------------------+
| Subtask | Điểm  | Ràng buộc bổ sung                                          |
+---------+-------+------------------------------------------------------------+
|    1    | 1,5   | N ≤ 20; M ≤ 50                                             |
|    2    | 1,5   | N ≤ 2×10^5; M = 0                                          |
|    3    | 1,5   | N ≤ 3 000; M ≤ 3 000                                       |
|    4    | 2,5   | Không có ràng buộc thêm                                    |
+---------+-------+------------------------------------------------------------+
**/

#define _debug 0

#if _debug == 1
void logout() {cerr << endl;}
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
int d;

long long cost[maxn];
struct QUERY {
  int l, r;
  long long w;
} R[maxn];

struct BRUTE {
  int diff[maxn];

  int get(int l, int r) {
    int right = diff[r];
    int left = l > 0 ? diff[l - 1] : 0;
    return right - left;
  }

  void solve() {
    long long res = -inf;
    for (int mask = 0; mask < (1 << n); mask++) {
      int ok = 1;
      int last = 0;
      long long total = 0;
      for (int i = 0; i < n; i++) {
        if ((mask >> i) & 1) {
          int dist = (i + 1) - last;
          if (dist > d) {
            ok = 0;
            break;
          }

          total -= cost[i + 1];
          last = i + 1;
        }
      }
      if ((n + 1) - last > d) {
        ok = 0;
      }


      if (!ok) continue;

      for (int i = 0; i < n; i++) diff[i] = 0;
      for (int i = 0; i < n; i++) {
        if ((mask >> i) & 1) {
          diff[i] = 1;
        }
        if (i > 0) diff[i] += diff[i - 1];
      }

      for (int i = 1; i <= m; i++) {
        int l = R[i].l - 1;
        int r = R[i].r - 1;

        if (get(l, r) > 0) total += R[i].w;
      }
      res = max(res, total);
    }

    cout << res;
  }

  bool is_subtask() {
    return n <= 20 && m <= 50;
  }
} brute;

struct SUB2 { /// SUBTASK 2
  long long dp[maxn];
  void solve() {
    deque<int> dq;

    cost[0] = cost[n + 1] = 0;
    for (int i = 1; i <= n + 1; i++) {
      int left = max(0, i - d);
      while (!dq.empty() && dq.front() < left) dq.pop_front();
      while (!dq.empty() && dp[dq.back()] < dp[i - 1]) dq.pop_back();
      dq.push_back(i - 1);

      if (!dq.empty()) {
        dp[i] = dp[dq.front()] - cost[i];
      }
    }

    cout << dp[n + 1];
  }

  bool is_subtask() {
    return m == 0;
  }

} sub2;

struct FULL { /// FULL
  long long segment[maxn << 2];
  long long lazy[maxn << 2];

  vector<pair<int, long long>> to_end[maxn]; /// r: l - value

  void push_down(int index) {
    if (!lazy[index]) return;

    segment[index << 1] += lazy[index];
    segment[index << 1 | 1] += lazy[index];

    lazy[index << 1] += lazy[index];
    lazy[index << 1 | 1] += lazy[index];

    lazy[index] = 0;
  }

  void set_value(int index, int l, int r, int qindex, long long val) {
    if (l == qindex && r == qindex) {
      segment[index] = val;
      lazy[index] = 0;
      return;
    }

    push_down(index);

    int mid = l + ((r - l) >> 1);
    if (qindex <= mid) {
      set_value(index << 1, l, mid, qindex, val);
    } else {
      set_value(index << 1 | 1, mid + 1, r, qindex, val);
    }
    segment[index] = max(segment[index << 1], segment[index << 1 | 1]);
  }

  void add_range(int index, int l, int r, int ql, int qr, long long val) {
    if (l > qr || r < ql) return;
    if (l >= ql && r <= qr) {
      segment[index] += val;
      lazy[index] += val;
      return;
    }

    push_down(index);

    int mid = l + ((r - l) >> 1);
    add_range(index << 1, l, mid, ql, qr, val);
    add_range(index << 1 | 1, mid + 1, r, ql, qr, val);
    segment[index] = max(segment[index << 1], segment[index << 1 | 1]);
  }

  long long fetch(int index, int l, int r, int ql, int qr) {
    if (l > qr || r < ql) return -inf;
    if (l >= ql && r <= qr) return segment[index];

    push_down(index);

    int mid = l + ((r - l) >> 1);
    long long left = fetch(index << 1, l, mid, ql, qr);
    long long right = fetch(index << 1 | 1, mid + 1, r, ql, qr);
    return max(left, right);
  }

  void solve() {
    for (int i = 1; i <= m; i++) {
      to_end[ R[i].r ].push_back({R[i].l, R[i].w});
    }

    cost[0] = cost[n + 1] = 0;

    set_value(1, 1, n + 2, 1, 0);
    for (int i = 2; i <= n + 2; i++) {
      long long dp = fetch(1, 1, n + 2, max(1, i - d), i - 1) - cost[i - 1];
      set_value(1, 1, n + 2, i, dp);

      int r = i - 1;
      for (const auto& x : to_end[r]) {
        int l = x.first;
        long long v = x.second;
        add_range(1, 1, n + 2, l + 1, r + 1, v);
      }
    }

    cout << fetch(1, 1, n + 2, n + 2, n + 2);
  }
} full;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("RELAY.INP", "r", stdin);
  freopen("RELAY.OUT", "w", stdout);

  cin >> n >> m >> d;
  for (int i = 1; i <= n; i++) cin >> cost[i];
  for (int i = 1; i <= m; i++) {
    cin >> R[i].l >> R[i].r >> R[i].w;
  }

  return full.solve(), 0;
}
