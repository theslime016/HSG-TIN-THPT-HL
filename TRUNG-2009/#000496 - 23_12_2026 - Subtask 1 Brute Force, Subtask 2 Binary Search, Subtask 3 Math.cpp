#include <bits/stdc++.h>
using namespace std;

/**
Bài 1. ĐÓNG THÙNG THẠCH ĐEN
Tại vùng chuyên canh thạch đen xã Tràng Định (tỉnh Lạng Sơn), có N hộ sản xuất thu hoạch được nguyên liệu khô với khối lượng lần lượt là a1, a2, ..., aN kilogam (các số nguyên dương). Để thuận tiện cho việc bảo quản và vận chuyển, hợp tác xã cần đặt sản xuất một loại thùng chứa đầy nhất có sức chứa nguyên dương X kilogam nằm trong khoảng máy ép hỗ trợ là [L, R].
Quy cách đóng thùng được thực hiện độc lập cho từng hộ (không trộn lẫn nguyên liệu giữa hai hộ khác nhau): hộ thứ i cần sử dụng đúng qi = ⌈ai / X⌉ thùng, trong đó ⌈z⌉ là số nguyên nhỏ nhất không bé hơn z. Khi đó, phần sức chứa dư thừa (hao hụt đóng gói) của hộ thứ i là qi × X – ai kilogam dương.
Hợp tác xã bị giới hạn phương tiện vận chuyển nên tổng số thùng của cả N hộ không được vượt quá B. Tổng chi phí đóng gói được tính bằng công thức:
    Chi phí(X) = c1 × (∑_{i=1}^N qi) + c2 × (∑_{i=1}^N (qi × X – ai))
trong đó c1 là chi phí mỗi vỏ thùng và c2 là chi phí phát triển mỗi đơn vị hao hụt.
Yêu cầu: Hãy xác định giá trị nguyên X ∈ [L, R] thỏa mãn tổng số thùng không vượt quá B sao cho tổng chi phí là nhỏ nhất. Nếu có nhiều giá trị X cùng đạt chi phí nhỏ nhất, hãy chọn giá trị X nhỏ nhất. Nếu không tồn tại phương án hợp lệ, in ra -1.
Dữ liệu vào (PACKING.INP):
• Dòng đầu tiên chứa 6 số nguyên N, L, R, c1, c2, B (1 ≤ N ≤ 2×10^5; 1 ≤ L ≤ R ≤ 10^9; 0 ≤ c1, c2 ≤ 10^4, c1 + c2 > 0; 1 ≤ B ≤ 10^12).
• Dòng thứ hai chứa N số nguyên dương a1, a2, ..., aN (1 ≤ ai ≤ 10^6).
Kết quả ra (PACKING.OUT):
• Nếu có nghiệm: ghi hai số nguyên trên một dòng, cách nhau bởi một dấu cách, lần lượt là chi phí nhỏ nhất và giá trị X nhỏ nhất tương ứng.
• Nếu không tồn tại phương án hợp lệ: ghi duy nhất số -1.
Ví dụ:
+---------------+----------------+---------------------------------------------------------------------------------+
| PACKING.INP   | PACKING.OUT    | GIẢI THÍCH                                                                      |
+---------------+----------------+---------------------------------------------------------------------------------+
| 4 2 10 5 1 8  | 36 5           | Các giá trị X = 2, 3 cần > 8 thùng (loại). Với X = 5, 7, 10 đều đạt chi phí    |
| 4 7 10 3      |                | tối thiểu 36 (lần lượt 6, 5, 4 thùng). Chọn X nhỏ nhất là 5.                    |
+---------------+----------------+---------------------------------------------------------------------------------+
| 3 1 10 4 0 5  | 12 9           | Vì c2 = 0 nên chỉ tính phí vỏ thùng. Với X = 9 và X = 10 đều dùng 3 thùng       |
| 6 8 9         |                | (chi phí 12). Chọn X nhỏ nhất là 9.                                             |
+---------------+----------------+---------------------------------------------------------------------------------+
| 3 1 5 2 3 2   | -1             | Có 3 hộ nên tối thiểu phải dùng 3 thùng, vượt quá B = 2. Không có phương án     |
| 5 5 5         |                | hợp lệ.                                                                         |
+---------------+----------------+---------------------------------------------------------------------------------+
Ràng buộc:
+---------+-------+------------------------------------------------------------+
| Subtask | Điểm  | Ràng buộc bổ sung                                          |
+---------+-------+------------------------------------------------------------+
|    1    | 1,5   | N ≤ 1000; ai ≤ 1000; R ≤ 1000                              |
|    2    | 1,5   | c2 = 0; N ≤ 2×10^5; ai ≤ 10^6; R ≤ 10^9                    |
|    3    | 1,5   | N ≤ 2×10^5; ai ≤ 10^5; R ≤ 10^5                            |
|    4    | 2,5   | Không có ràng buộc thêm                                    |
+---------+-------+------------------------------------------------------------+
Trang 1/4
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
int n;

long long L, R;
long long c1, c2;
long long B;

int A[maxn];

struct BRUTE { /// SUBTASK 1
  const long long inf = 1e18;
  long long get_cost(long long x) {
    long long cost = 0;
    long long total_q = 0;
    for (int i = 1; i <= n; i++) {
      long long q = ((A[i] + x - 1)/x);
      long long rem = q * x - A[i];
      cost += c1 * q + c2 * rem;
      total_q += q;
    }
    return total_q <= B ? cost : inf;
  }

  void solve() {
    long long res = inf;
    long long min_cost = inf;
    for (long long x = L; x <= R; x++) {
      long long cost = get_cost(x);
      if (cost < min_cost || (cost == min_cost && x < res)) {
        min_cost = cost;
        res = x;
      }
    }
    if (min_cost == inf) {
      cout << -1;
    } else {
      cout << min_cost << ' ' << res;
    }
  }

  bool is_subtask() {
    if (n > 1000) return false;
    if (R > 1000) return false;

    for (int i = 1; i <= n; i++) {
      if (A[i] > 1000) return false;
    }
    return true;
  }

} brute;

struct SUB2 : BRUTE { /// SUBTASK 2
  void solve() {
    long long l = L;
    long long r = R;
    long long min_cost = get_cost(R);

    if (min_cost == inf) {
      cout << -1;
      return;
    }

    for (long long d = R - L; d > 0; d >>= 1) {
      while (r - d >= l && get_cost(r - d) == min_cost) r -= d;
    }

    cout << min_cost << ' ' << r;
  }

  bool is_subtask() {
    return c2 == 0;
  }

} sub2;

struct FULL { /// FULL
  static const long long inf = 4e18;
  static const int maxval = 1e6 + 5;
  long long cnt[maxval];

  void solve() {
    long long m = 0;
    long long total = 0;
    for (int i = 1; i <= n; i++) {
      cnt[A[i]]++;
      m = max(m, (long long)A[i]);
      total += A[i];
    }

    for (int i = 1; i <= m; i++) cnt[i] += cnt[i - 1];

    long long best_x = inf;
    long long min_val = inf;

    auto make = [&](int x, long long q) {
      if (q > B) return;
      long long val = c1 * q + c2 * (x * q - total);

      if (val < min_val || (val == min_val && x < best_x)) {
        best_x = x;
        min_val = val;
      }
    };

    for (int x = L; x <= min(R, m - 1); x++) {
      long long q = 0;
      for (int k = x; k <= m; k += x) {
        q += n - cnt[k];
      }
      make(x, q + n);
    }

    if (R >= m) {
      make(max(L, m), n);
    }

    if (best_x == inf) {
      cout << -1;
    } else {
      cout << min_val << ' ' << best_x << '\n';
    }
  }

} full;

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("PACKING.INP", "r", stdin);
  freopen("PACKING.OUT", "w", stdout);

  cin >> n;
  cin >> L >> R;
  cin >> c1 >> c2;
  cin >> B;

  for (int i = 1; i <= n; i++) cin >> A[i];

  return full.solve(), 0;

  if (sub2.is_subtask())
    return sub2.solve(), 0;

  return brute.solve(), 0;

}
