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

const int maxperson = 52;
const int maxgroup = 12;
const int maxhate = 1600;
const long long mod = 1e9 + 7;

int person_num, group_num, hate_num;

int get_group[maxperson]; /// person_index -> group_index
pair<int, int> hate[maxhate];

struct BRUTE { /// SUBTASK 1

  int is_hate[maxperson][maxperson];
  vector<int> group[maxgroup]; /// group_index -> person_index

  int selected[maxgroup]; /// group_index -> person_index
  int move_to[maxgroup]; /// group_index -> other_group_index

  long long res = 0;

  void check() {
    iota(move_to, move_to + group_num + 1, 0);
    do {
      int can_move = 1;
      for (int i = 1; i <= group_num; i++) {
        if (move_to[i] == i) {
          can_move = 0;
          break;
        }
      }
      if (!can_move)
        continue;

      int valid = 1;
      for (int i = 1; i <= group_num; i++) {
        int other_group_index = move_to[i];
        int person = selected[i];

        int cnt_hater = 0;
        int cnt = 0;
        for (int other_person : group[other_group_index]) {
          if (other_person == selected[other_group_index])
            continue;
          cnt_hater += is_hate[other_person][person];
          cnt++;
        }

        if (cnt/2 < cnt_hater) {
          valid = 0;
          break;
        }
      }

      if (valid)
        res = (res + 1) % mod;

    } while (next_permutation(move_to + 1, move_to + group_num + 1));
  }

  void make_dfs(int group_index) {
    if (group_index > group_num) {
      check();
      return;
    }

    for (int person : group[group_index]) {
      selected[group_index] = person;
      make_dfs(group_index + 1);
    }
  }

  void solve() {
    for (int i = 1; i <= hate_num; i++) {
      int from = hate[i].first;
      int to = hate[i].second;
      is_hate[from][to] = 1;
    }

    for (int i = 1; i <= person_num; i++) {
      group[get_group[i]].push_back(i);
    }

    make_dfs(1);
    cout << res;
  }

  bool is_subtask() {
    return person_num <= 50 && group_num <= 5;
  }

} brute;

struct FULL { /// FULL

  static const int maxmask = 1 << maxgroup;

  int is_hate[maxperson][maxperson];
  int can_move[maxperson][maxperson];
  vector<int> adj[maxperson];
  /// from -> to

  vector<int> group[maxgroup]; /// group_index -> person_index


  long long f[maxmask][maxperson]; /// ways to create 1 cycle in mask end with this person
  long long cycle[maxmask]; /// total ways from f[mask][all person]
  long long dp[maxmask]; /// res

  void make_dp() {
    for (int this_group = 0; this_group < group_num; this_group++) {
      for (int start : group[this_group + 1]) {
        memset(f, 0, sizeof f);

        f[(1 << this_group)][start] = 1;
        for (int mask = (1 << this_group); mask < (1 << group_num); mask++) {
          if ((mask & -mask) != (1 << this_group))
            continue;

          for (int person = 1; person <= person_num; person++) {
            if (f[mask][person] == 0)
              continue;

            if (mask != (1 << this_group) && can_move[person][start]) {
              cycle[mask] = (cycle[mask] + f[mask][person]) % mod;
            }

            for (int next_person : adj[person]) {
              int next_group = get_group[next_person] - 1;
              if (next_group <= this_group)
                continue;
              if ((mask >> next_group) & 1)
                continue;
              int next_mask = mask | (1 << next_group);

              f[next_mask][next_person] = (f[next_mask][next_person] + f[mask][person]) % mod;

            }
          }

        }

      }
    }

    dp[0] = 1;
    for (int mask = 1; mask < (1 << group_num); mask++) {
      int start = mask & -mask;
      if (start == 0)
        continue;

      for (int sub_mask = mask; sub_mask > 0; sub_mask--, sub_mask = sub_mask & mask) {
        int this_start = sub_mask & -sub_mask;
        if (start != this_start) continue;

        long long local = (dp[mask ^ sub_mask] * cycle[sub_mask]) % mod;
        dp[mask] = (dp[mask] + local) % mod;
      }
    }

    #if _debug == 1
    for (int mask = 0; mask < (1 << group_num); mask++) {
      debug(bitset<10>(mask), cycle[mask], dp[mask]);
    }
    #endif // _debug

    cout << dp[ (1 << group_num) - 1 ];
  }

  void solve() {
    for (int i = 1; i <= hate_num; i++) {
      int from = hate[i].first;
      int to = hate[i].second;
      is_hate[from][to] = 1;
    }

    for (int i = 1; i <= person_num; i++) {
      group[ get_group[i] ].push_back(i);
    }

    for (int from = 1; from <= person_num; from++) {
      for (int to = 1; to <= person_num; to++) {
        if (get_group[from] == get_group[to])
          continue;

        int cnt_hater = 0;
        int cnt = 0;

        for (int other_person : group[get_group[to]]) {
          if (other_person == to)
            continue;
          cnt_hater += is_hate[other_person][from];
          cnt++;
        }
        can_move[from][to] = (cnt/2 >= cnt_hater);
        if (can_move[from][to]) adj[from].push_back(to);
      }
    }

    #if _debug == 1
    for (int from = 1; from <= person_num; from++) {
      cerr << "from: " << from << ":" << endl;
      for (int to : adj[from]) {
        cerr << to << ' ';
      }
      newline;
    }
    #endif // _debug

    make_dp();
  }

} full;


int main() {
  cin.tie(0)->sync_with_stdio(0);

#if _debug == 1
  freopen("input.inp", "r", stdin);

#elif _debug == 2
  freopen("input.inp", "r", stdin);

#else
  freopen("ROTATION.INP", "r", stdin);
  freopen("ROTATION.OUT", "w", stdout);

#endif // _debug

  cin >> person_num >> group_num >> hate_num;
  for (int i = 1; i <= person_num; i++)
    cin >> get_group[i];

  for (int i = 1; i <= hate_num; i++)
    cin >> hate[i].first >> hate[i].second;

  if (brute.is_subtask())
    brute.solve();
  else
    full.solve();

}
