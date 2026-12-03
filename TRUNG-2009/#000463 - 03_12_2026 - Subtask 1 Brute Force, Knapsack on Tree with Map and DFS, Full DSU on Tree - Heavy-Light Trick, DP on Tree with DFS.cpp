#include <bits/stdc++.h>
using namespace std;

/**
Ten tep chuong trinh : SATNET.* (C++ / Pascal / Python)
Ten tep du lieu vao  : SATNET.INP
Ten tep du lieu ra   : SATNET.OUT
Gioi han thoi gian   : 2.0 giay
Gioi han bo nho      : 512 MB
================================================================================

BOI CANH & MO TA BAI TOAN
-------------------------
Trong khuon kho de an "Ha tang Vien thong Xuyen luc dia 2045", Bo Khoa hoc va
Cong nghe tien hanh trien khai mang luoi truyen dan du lieu luong tu gom N tram
thu phat mat dat, duoc danh so tu 1 den N. Tren ban do quy hoach phang chuan hoa
theo he toa do De-cac vuong goc Oxy, tram thu i (1 <= i <= N) duoc dat co dinh
tai vi tri co toa do nguyen (X_i, Y_i).

Do hien tuong nhieu xa tang dien ly nghiem trong o dai tan thap, cac tram khong
the thiet lap lien ket vo tuyen truc tiep xuyen khong gian ma bat buoc phai
truyen tin hieu thong qua he thong gom dung N - 1 tuyen cap quang luong tu sieu
dan hai chieu. Tuyen cap thu j (1 <= j <= N - 1) noi truc tiep hai tram phan
biet u_j va v_j, co chieu dai vat ly la L_j (tinh bang met). He thong cap quang
duoc thiet ke toi uu hoa chi phi nen dam bao giua hai tram bat ky tren toan mang
luon ton tai duy nhat mot duong di don thong qua cac tuyen cap da lap dat. Tram
dieu hanh trung tam duoc dat tai tram so 1, dong vai tro la nut goc dieu phoi
toan bo kien truc phan cap cua mang luoi.

Theo quy chuan ky thuat cua Tap doan Vien thong Luong tu:
- Moi tram i duoc trang bi mot bo phat song hoat dong co dinh tren kenh tan so
  mang nhan nguyen duong C_i (1 <= C_i <= N).
- Khi kich hoat che do phat xung cong suat cao, tram i tieu thu mot luong dien
  nang du tru la W_i (don vi: kWh), dong thoi mang lai chi so gia tri chien luoc
  cho toan vung phu song la V_i.
- Ngoai ra, do sai so vi tri dia ly, moi tram i phat sinh mot do lech pha toa do
  cuc bo la delta_i = X_i - Y_i. Tuy nhien, bo dieu pha trung tam tai tram 1 co
  kha nang tu dong triet tieu toan bo tong do lech pha Tong(delta_i voi i thuoc
  S) cua moi tap tram S duoc kich hoat dong thoi, mien la tong dien nang tieu
  thu cua tap S khong vuot qua nguong chiu tai cho phep cua tram bien ap khu
  vuc.
- Ve mat tre truyen dan: mac du goi tin dong bo xuat phat tu tram 1 mat thoi
  gian ti le thuan voi tong chieu dai cap L_j tren duong di de toi tung tram, he
  thong luu tru dem luong tu tai moi tram cho phep giu trang thai cho len toi
  10^18 nano-giay - lon hon nhieu so voi tong chieu dai toan bo N - 1 tuyen cap
  cong lai - do do do tre truyen dan khong lam anh huong den tinh kha thi cua
  cac phuong an kich hoat.

De danh gia hieu nang van hanh cua tung phan vung hanh chinh, Ban Quan ly dinh
nghia phan vung quan ly cua tram r, ky hieu la T(r), la tap hop bao gom tram r
cung toan bo cac tram nhan r lam tram tien boi tren duong di don tu tram dieu
hanh trung tam 1 toi tram do (noi cach khac, T(r) la cay con goc r khi coi cay
co goc tai 1).

Trong mot phan vung T(r) bat ky, voi moi kenh tan so c (1 <= c <= N), goi
freq(r, c) la so luong tram x thuoc T(r) co kenh tan so C_x = c. De tranh hien
tuong nhieu pha triet tieu (destructive phase interference) khien tin hieu bi
suy hao hoan toan, cac ky su da thiet lap hai hang so hieu chuan toan cuc la he
so khuech dai alpha va hang so bu nhiet beta (alpha, beta la cac so nguyen
duong). Tu do, Chi so Cong huong cua kenh tan so c trong phan vung T(r) duoc xac
dinh boi cong thuc:

    R(r, c) = alpha * freq(r, c) + beta

Mot tram x thuoc T(r) duoc goi la DAT CHUAN DONG BO doi voi phan vung T(r) neu
va chi neu kenh tan so C_x cua no co Chi so Cong huong trong phan vung T(r)
khong nho hon nguong cong huong toi thieu:

    R_min = alpha * M + beta

trong do M la bac cong huong chuan cua he thong.

Ban Quan ly dua ra Q kich ban kiem thu doc lap. O kich ban thu q (1 <= q <= Q),
nguoi ta chi dinh mot tram goc phan vung r_q va mot han muc dien nang toi da
B_q. Ban can lua chon mot tap hop S la tap con cua T(r_q) (co the rong) gom cac
tram sao cho thoa man dong thoi cac dieu kien sau:
1. Moi tram x thuoc S deu phai dat chuan dong bo doi voi phan vung T(r_q).
2. Tong dien nang tieu thu khong vuot qua han muc cho phep:
   Tong(W_x voi x thuoc S) <= B_q.
3. Tong chi so gia tri chien luoc Tong(V_x voi x thuoc S) la LON NHAT CO THE
   (neu S rong, tong gia tri duoc tinh bang 0).

Yeu cau: Hay lap trinh giup Ban Quan ly tinh tong chi so gia tri chien luoc lon
nhat dat duoc cho tung kich ban trong so Q kich ban da cho.

DU LIEU VAO (SATNET.INP)
------------------------
- Dong dau tien chua bon so nguyen duong N, K, M, Q
  (1 <= N <= 10^4; 1 <= K <= 500; 1 <= M <= N; 1 <= Q <= N).
- Dong thu hai chua hai so nguyen duong alpha, beta
  (1 <= alpha, beta <= 10^6).
- Trong N dong tiep theo, dong thu i (1 <= i <= N) chua nam so nguyen
  X_i, Y_i, C_i, W_i, V_i mo ta thong so cua tram thu i
  (-10^9 <= X_i, Y_i <= 10^9; 1 <= C_i <= N; 1 <= W_i <= K; 1 <= V_i <= 10^9).
- Trong N - 1 dong tiep theo, dong thu j (1 <= j <= N - 1) chua ba so nguyen
  u_j, v_j, L_j mo ta tuyen cap quang thu j
  (1 <= u_j, v_j <= N; u_j != v_j; 1 <= L_j <= 10^9).
- Trong Q dong cuoi cung, dong thu q (1 <= q <= Q) chua hai so nguyen r_q, B_q
  mo ta kich ban kiem thu thu q (1 <= r_q <= N; 0 <= B_q <= K).

DU LIEU RA (SATNET.OUT)
-----------------------
- Gom Q dong, dong thu q (1 <= q <= Q) ghi mot so nguyen duy nhat la tong chi so
  gia tri chien luoc lon nhat tim duoc cho kich ban thu q.

RANG BUOC & CHIA DIEM (SUBTASKS)
--------------------------------
- Subtask 1 (15% so diem): N <= 20; Q <= 20.
- Subtask 2 (20% so diem): N <= 1000; K <= 100; Q <= 1000.
- Subtask 3 (20% so diem): M = 1.
- Subtask 4 (20% so diem): W_i = 1 voi moi 1 <= i <= N.
- Subtask 5 (25% so diem): Khong co rang buoc gi them.

VI DU
-----
[SATNET.INP]
5 5 2 3
3 7
0 0 1 2 10
10 5 2 3 20
-4 8 1 2 15
12 6 2 2 18
11 2 3 1 50
1 2 10
1 3 25
2 4 14
2 5 8
2 5
1 4
3 5

[SATNET.OUT]
38
33
0

GIAI THICH VI DU
----------------
Nguong cong huong toi thieu la R_min = 3 * 2 + 7 = 13. Mot kenh tan so c trong
phan vung T(r) co Chi so Cong huong R(r, c) = 3 * freq(r, c) + 7 >= 13 khi va
chi khi kenh tan so do xuat hien it nhat 2 lan trong T(r):

- Kich ban 1 (r_1 = 2, B_1 = 5): Phan vung T(2) = {2, 4, 5}. Kenh tan so 2 xuat
  hien 2 lan (tai tram 2 va 4), kenh tan so 3 chi xuat hien 1 lan (tai tram 5).
  Do do chi co tram 2 va tram 4 dat chuan dong bo. Chon ca hai tram nay tieu ton
  W_2 + W_4 = 3 + 2 = 5 <= 5 kWh, thu duoc gia tri V_2 + V_4 = 20 + 18 = 38.

- Kich ban 2 (r_2 = 1, B_2 = 4): Phan vung T(1) = {1, 2, 3, 4, 5}. Cac tram dat
  chuan dong bo gom {1, 2, 3, 4} (kenh 1 xuat hien 2 lan, kenh 2 xuat hien 2
  lan; tram 5 dung kenh 3 chi xuat hien 1 lan nen bi loai). Voi han muc B_2 = 4,
  phuong an toi uu la chon tram 3 va tram 4 voi tong dien nang 2 + 2 = 4 <= 4 va
  tong gia tri 15 + 18 = 33.

- Kich ban 3 (r_3 = 3, B_3 = 5): Phan vung T(3) = {3} khong co tram nao dat
  chuan dong bo nen chi co the chon tap rong, ket qua bang 0.
**/

#define _debug 1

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

const int maxn = 1e4 + 5;
const int maxcost = 505;

int n, k, m, q;
int alpha, beta;

struct NODE {
  int color;
  int cost;
  long long profit;
  /// min:cost - max:profit
} node[maxn];
struct QUERY {
  int root;
  long long max_cost;
} query[maxn];

vector<int> adj[maxn];

struct BRUTE { /// SUBTASK 1
  /// color-cnt -> R(root, color)
  /// -> choice: Take color->node?

  map<int, int> cnt[maxn]; /// color-cnt
  map<int, vector<int>> cand[maxn]; /// color - node_index

  long long dp[maxn][maxcost];

  long long base_R;
  long long get_R(int root, int color) {
    return 1LL * cnt[root][color] * alpha + beta;
  }

  void make_dfs(int index, int parent) {
    cnt[index][ node[index].color ]++;
    cand[index][ node[index].color ].push_back(index);
    for (int x : adj[index]) {
      if (x == parent)
        continue;

      make_dfs(x, index);

      for (const auto& t : cnt[x]) {
        cnt[index][t.first] += t.second;
      }

      for (const auto& color_vect : cand[x]) {
        for (int node_index : color_vect.second) {
          cand[index][color_vect.first].push_back(node_index);
        }
      }
    }

    for (const auto& color_vect : cand[index]) {
      int color = color_vect.first;
      long long R = get_R(index, color);
      if (R < base_R)
        continue;

      for (int node_index : color_vect.second) {
        for (int rem_cost = maxcost - node[node_index].cost - 1; rem_cost >= 0; rem_cost--) {
          dp[index][rem_cost + node[node_index].cost] = max(dp[index][rem_cost] + node[node_index].profit, dp[index][rem_cost + node[node_index].cost]);
        }
      }

    }

  }


  void solve() {
    base_R = 1LL * alpha * m + beta;
    make_dfs(1, 0);

//#if _debug == 1
//    for (int i = 1; i <= n; i++) {
//      for (const auto& color_vect : cand[i]) {
//        int color = color_vect.first;
//        debug(i, color, cnt[i][color]);
//
//        cerr << "node_index: " << endl;
//        for (int node_index : color_vect.second) {
//          cerr << node_index << ' ';
//        }
//
//        newline;
//      }
//      newline;
//    }
//#endif // _debug

    for (int i = 1; i <= q; i++) {
      cout << dp[query[i].root][query[i].max_cost] << '\n';
    }

  }

  bool is_subtask() {
    return n <= 20 && q <= 20;
  }

} brute;


struct FULL {
  int child[maxn];
  int heavy[maxn]; /// parent_index -> child_index

  void make_heavy(int index, int parent) {
    child[index]++;
    for (int x : adj[index]) {
      if (x == parent) continue;

      make_heavy(x, index);
      if (child[x] > child[heavy[index]]) heavy[index] = x;
      child[index] += child[x];
    }
  }

  long long dp[maxcost];
  vector<int> wait[maxn]; /// color -> node_index
  int cnt[maxn]; /// color -> cnt

  vector<pair<int, int>> to_query[maxn]; /// root -> max_cost - query_index
  long long query_res[maxn];

  void make_clear(int index, int parent) {
    cnt[ node[index].color ] = 0;
    wait[ node[index].color ].clear();
    for (int x : adj[index]) {
      if (x == parent) continue;
      make_clear(x, index);
    }
  }

  void add_dp(int index) {
    int color = node[index].color;
    cnt[ color ]++;
    wait[ color ].push_back(index);

    if (cnt[ color ] >= m) {
      for (int x : wait[ color ]) {
        for (int rem_cost = k; rem_cost - node[x].cost >= 0; rem_cost--) {
          dp[rem_cost] = max(dp[rem_cost], dp[rem_cost - node[x].cost] + node[x].profit);
        }
      }
      wait[ color ].clear();
    }

  }

  void make_dp(int index, int parent) {
    add_dp(index);
    for (int x : adj[index]) {
      if (x == parent) continue;
      make_dp(x, index);
    }
  }

  void make_dfs(int index, int parent) {
    for (int x : adj[index]) {
      if (x == parent) continue;
      if (x == heavy[index]) continue;

      make_dfs(x, index);
      make_clear(x, index);
      memset(dp, 0, sizeof dp);
    }

    if (heavy[index] != 0) make_dfs(heavy[index], index);
    add_dp(index);
    for (int x : adj[index]) {
      if (x == parent) continue;
      if (x == heavy[index]) continue;
      make_dp(x, index);
    }

    for (const auto& t : to_query[index]) {
      int max_cost = t.first;
      int query_index = t.second;
      query_res[query_index] = dp[max_cost];
    }
  }

  void solve() {
    for (int i = 1; i <= q; i++) {
      to_query[ query[i].root ].push_back({query[i].max_cost, i});
    }

    make_heavy(1, 0);

    make_dfs(1, 0);

    for (int i = 1; i <= q; i++) {
      cout << query_res[i] << '\n';
    }
  }
} full;


int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else

#endif // _debug

  cin >> n >> k >> m >> q;
  cin >> alpha >> beta;

  for (int i = 1; i <= n; i++) {
    long long x, y;
    int color;
    int cost;
    long long profit;
    cin >> x >> y >> color >> cost >> profit;
    node[i] = {color, cost, profit};
  }

  for (int i = 1; i < n; i++) {
    int a, b;
    long long len;
    cin >> a >> b >> len;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }

  for (int i = 1; i <= q; i++) {
    int root;
    int max_cost;
    cin >> root >> max_cost;
    query[i] = {root, max_cost};
  }

  if (brute.is_subtask()) brute.solve();
  else full.solve();
}

