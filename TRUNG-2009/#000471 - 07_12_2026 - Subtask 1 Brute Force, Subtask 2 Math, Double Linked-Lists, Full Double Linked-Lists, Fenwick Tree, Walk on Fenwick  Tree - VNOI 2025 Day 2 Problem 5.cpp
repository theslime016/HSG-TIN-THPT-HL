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
#define debugtitle cerr << __PRETTY_FUNCTION__ << " line: " << __LINE__ << endl
#define newline cerr << endl

#else
#define debug(...) (void(0))
#define debugtitle (void(0))
#define newline (void(0))

#endif // _debug

const int maxq = 5e5 + 5;
int q;

struct QUERY {
  int type;
  long long a, b;
} query[maxq];

struct SUBTASK1 { /// SUBTASK 1
  static const int maxk = 250'000;

  void solve() {
    vector<int> B;
    int A = 1;

    B.reserve(maxk);
    B.push_back(0);

    for (int i = 1; i <= q; i++) {
      if (query[i].type == 1) {
        int x = query[i].a;
        int k = query[i].b;

        for (int j = 0; j < B.size(); j++) {
          if (B[j] == x) {
            B.insert(B.begin() + j + 1, k, 0);
            iota(B.begin() + j + 1, B.begin() + j + k + 1, A);
            A += k;
            break;
          }
        }
      } else if (query[i].type == 2) {
        int y = query[i].a;
        int h = query[i].b;

        for (int j = 0; j < B.size(); j++) {
          if (B[j] == y) {
            B.erase(B.begin() + j + 1, B.begin() + j + h + 1);
            break;
          }
        }
      } else if (query[i].type == 3) {
        int l = query[i].a;
        int r = query[i].b;

        long long sum = 0;
        for (int j = l - 1; j <= r - 1; j++) {
          sum += B[j];
        }

        cout << sum << '\n';
      }
    }
  }

  bool is_subtask() {
    if (q > 500)
      return false;

    for (int i = 1; i <= q; i++) {
      if (query[i].type == 1 && query[i].b > 500) {
        return false;
      }
    }
    return true;
  }
} subtask1;

struct SUBTASK_BASE { /// -> SUBTASK 2 3 4 5
  static const int maxnode = (maxq << 1) + 10;

  int node_cnt = 0;
  int birth[maxnode];
  /// index -> timer

  int L[maxnode], R[maxnode];
  /// index -> value
  int prv[maxnode], nxt[maxnode];
  /// index -> index

  map<int, int> mp;
  /// value R - index

  void insert_after(int index, int other_index) {
    int next_index = nxt[index];

    nxt[index] = other_index;
    prv[other_index] = index;
    nxt[other_index] = next_index;
    if (next_index != -1) {
      prv[next_index] = other_index;
    }
  }

  void erase_at(int index) {
    int left = prv[index];
    int right = nxt[index];

    if (left != -1)
      nxt[left] = right;
    if (right != -1)
      prv[right] = left;
  }

  int new_node(int left, int right, int birthday) {
    int index = ++node_cnt;
    L[index] = left;
    R[index] = right;
    birth[index] = birthday;
    mp[right] = index;
    return index;
  }

  int split(int value) {
    /// [L, R] -> [L, x] + [x + 1, R]
    auto it = mp.lower_bound(value);

    int index = it->second;
    if (R[index] == value)
      return index;

    int right = R[index];

    R[index] = value;
    mp[value] = index;

    int next_index = ++node_cnt;
    L[next_index] = value + 1;
    R[next_index] = right;
    mp[right] = next_index;
    birth[next_index] = birth[index];
    insert_after(index, next_index);

    return index;
  }

  void init() {
    memset(prv, -1, sizeof prv);
    memset(nxt, -1, sizeof nxt);
    int index_0 = new_node(0, 0, 0);
  }
};

struct SUBTASK2 : SUBTASK_BASE {

  void solve() {
    int A = 1;

    SUBTASK_BASE::init();

    for (int i = 1; i <= q; i++) {
      if (query[i].type == 1) {
        int x = query[i].a;
        int k = query[i].b;

        int index = split(x);
        int mid_index = new_node(A, A + k - 1, i);
        A += k;
        insert_after(index, mid_index);
      } else if (query[i].type == 2) {
        int y = query[i].a;
        int h = query[i].b;

        int index = nxt[split(y)];
        while (h > 0) {
          int next_index = nxt[index];
          int len = R[index] - L[index] + 1;
          if (h >= len) {
            h -= len;
            mp.erase(R[index]);

            erase_at(index);
            index = next_index;
          } else {
            L[index] += h;
            h = 0;
          }
        }

      } else if (query[i].type == 3) {
        int l = query[i].a;
        int r = query[i].b;

        int index = 1;
        int pos = 1;
        long long res = 0;
        while (pos <= r) {
          int len = R[index] - L[index] + 1;

          int left = max(pos, l);
          int right = min(pos + len - 1, r);

          if (right >= left) {
            long long start = L[index] + (left - pos);
            long long stop = R[index] - ((pos + len - 1) - right);
            long long sum = 1LL * (stop - start + 1) * (stop + start) / 2;
            res += sum;
          }

          pos += len;
          index = nxt[index];
        }
        cout << res << '\n';
      }

    }
  }

  bool is_subtask() {
    return q <= 5'000;
  }
} subtask2;

namespace FULL {
static const int maxbit = 20;
static const int maxnode = SUBTASK_BASE::maxnode;

vector<int> to_birth[maxq]; /// index on birthday
vector<int> to_death[maxq]; /// index on deathday

int get_pos[maxnode]; /// node_index -> pos in B
int get_index[maxnode]; /// pos in B -> node_index
long long get_sum[maxnode]; /// node_index -> sum

int death[maxnode]; /// index -> timer

SUBTASK_BASE alive, task;

int new_node(int left, int right, int birthday) {
  int index = alive.node_cnt + 1;
  alive.node_cnt++;
  task.node_cnt++;
  alive.L[index] = task.L[index] = left;
  alive.R[index] = task.R[index] = right;
  alive.birth[index] = task.birth[index] = birthday;

  alive.mp[right] = index;

  return index;
}

int split(int value) {
  auto it = alive.mp.lower_bound(value);
  int index = it->second;

  if (alive.R[index] == value)
    return index;

  /// [L, value] + [value + 1, R]
  /// index         other_index
  int other_index = new_node(value + 1, alive.R[index], alive.birth[index]);

  alive.R[index] = task.R[index] = value;
  alive.mp[value] = index;

  alive.insert_after(index, other_index);
  task.insert_after(index, other_index);

  return index;
}

struct FENWICK {
  long long pref[maxnode];
  long long cnt[maxnode];

  void update(int index, long long pref_value, long long cnt_value) {
    for (; index < maxnode; index += index & -index) {
      pref[index] += pref_value;
      cnt[index] += cnt_value;
    }
  }

  long long make_sum(int req) {
    if (req == 0)
      return 0;

    int pos = 0;
    int this_cnt = 0;
    long long this_pref = 0;
    for (int exp = maxbit; exp >= 0; exp--) {
      int new_pos = pos + (1 << exp);

      if (new_pos >= maxnode)
        continue;
      if (this_cnt + cnt[new_pos] >= req)
        continue;

      this_pref += pref[new_pos];
      this_cnt += cnt[new_pos];
      pos = new_pos;
    }

    pos++;
    int index = get_index[pos];
    int rem_cnt = req - this_cnt;

    long long left = alive.L[index];
    long long right = alive.L[index] + rem_cnt - 1;

    long long sum = (right - left + 1) * (left + right) / 2;

    return this_pref + sum;
  }

} fenwick;

void solve() {
  int A = 1;

  alive.init();
  task.init();

  for (int i = 1; i <= q; i++) {
    if (query[i].type == 1) {
      int x = query[i].a;
      int k = query[i].b;

      int index = split(x);
      int mid_index = new_node(A, A + k - 1, i);
      A += k;
      alive.insert_after(index, mid_index);
      task.insert_after(index, mid_index);
    } else if (query[i].type == 2) {
      int y = query[i].a;
      int h = query[i].b;

      int index = alive.nxt[split(y)];
      while (h > 0) {
        int next_index = alive.nxt[index];
        int len = alive.R[index] - alive.L[index] + 1;
        if (len <= h) {
          alive.erase_at(index);
          alive.mp.erase(alive.R[index]);
          death[index] = i;
          h -= len;
        } else {
          int right = alive.L[index] + h - 1;
          int other_index = split(right);
          death[other_index] = i;

          alive.erase_at(other_index);
          alive.mp.erase(alive.R[other_index]);
          h = 0;
        }
        index = next_index;
      }
    }

  }

  for (int pos = 1, index = 1; index != -1; index = task.nxt[index], pos++) {
    get_pos[index] = pos;
    get_index[pos] = index;

    long long sum = 1LL * (task.R[index] - task.L[index] + 1) * (1LL * task.R[index] + task.L[index]) / 2;
    get_sum[index] = sum;

    to_birth[task.birth[index]].push_back(index);
    if (death[index])
      to_death[death[index]].push_back(index);
  }

#if _debug == 1
  for (int i = 1; i <= task.node_cnt; i++) {
    debug(i, task.L[i], task.R[i]);
    debug(task.birth[i], death[i]);
    debug(task.prv[i], task.nxt[i]);
    debug(get_sum[i]);
    newline;
  }

  newline;
  for (int pos = 1; pos <= task.node_cnt; pos++) {
    int index = get_index[pos];
    debug(pos, index, task.L[index], task.R[index]);
  }

  newline;
  for (int time = 0; time <= q; time++) {
    if (to_death[time].size()) {
      cerr << "to_death " << time << ": " << endl;
      for (int x : to_death[time])
        cerr << x << ' ';
      newline;
    }
  }

  newline;
#endif // _debug

  fenwick.update(1, 0, 1);

  for (int i = 1; i <= q; i++) {
    if (query[i].type != 3) {
      for (int index : to_birth[i]) {
        fenwick.update(get_pos[index], get_sum[index], task.R[index] - task.L[index] + 1);
      }
      for (int index : to_death[i]) {
        fenwick.update(get_pos[index], -get_sum[index], -(task.R[index] - task.L[index] + 1));
      }

    } else {
      int l = query[i].a;
      int r = query[i].b;

      long long res = fenwick.make_sum(r) - fenwick.make_sum(l - 1);

      cout << res << '\n';
    }
  }

}

}

int main() {
  cin.tie(0)->sync_with_stdio(0);

  freopen("TSEQ.INP", "r", stdin);
  freopen("TSEQ.OUT", "w", stdout);

  cin >> q;
  for (int i = 1; i <= q; i++) {
    cin >> query[i].type >> query[i].a >> query[i].b;
  }

  if (subtask1.is_subtask())
    return subtask1.solve(), 0;
  if (subtask2.is_subtask())
    return subtask2.solve(), 0;

  return FULL::solve(), 0;

}
