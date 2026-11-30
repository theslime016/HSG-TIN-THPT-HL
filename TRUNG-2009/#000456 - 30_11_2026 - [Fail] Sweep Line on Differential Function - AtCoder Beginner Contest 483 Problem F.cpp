#include <bits/stdc++.h>
using namespace std;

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

const int maxn = 5e5 + 5;
const int maxquery = 2e5 + 5;
const int inf = 1e9;

int n, q;

pair<int, int> input[maxn];

struct TASK {
  int a, b;
  int cnt;
};
vector<TASK> task;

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
    cin >> input[i].first >> input[i].second;
  }
  sort(input + 1, input + n + 1);

  {
    pair<int, int> last{-1, -1};
    int cnt = 0;
    for (int i = 1; i <= n; i++) {
      if (last == input[i])
        cnt++;
      else {
        if (cnt != 0) task.push_back({last.first, last.second, cnt});
        last = input[i];
        cnt = 1;
      }
    }
      task.push_back({last.first, last.second, cnt});
  }

  #if _debug == 1
  for (const auto& t : task) {
    debug(t.a, t.b, t.cnt);
  }
  newline;
  #endif // _debug

  vector<pair<int, long long>> events; /// value_x - f'(x + A)
  for (const auto& t : task) {
    if (t.b == 1) continue;

    int start = -t.a; /// f'(0)
    long long start_value = 1LL * t.cnt;

    int stop = t.b - t.a; /// f'(b)
    long long stop_value = -1LL * t.b * t.cnt;

    events.push_back({start, start_value});
    if (start != stop) events.push_back({stop, stop_value});

    int next_start = stop + 1; /// f'(b + 1)
    long long next_start_value = 1LL * t.b * t.cnt;
    events.push_back({next_start, next_start_value});

    for (int i = 2 * t.b; i - t.a <= maxn + 1; i += t.b) {
      /// i = x + a = u * b (2 <= u <= ???)
      int current_end = i - t.a;
      int next_begin = current_end + 1;
      events.push_back({current_end, stop_value});
      events.push_back({next_begin, next_start_value});
    }
  }

  sort(events.begin(), events.end());



  #if _debug == 1
  newline;
  debug(events.size());
//  cerr << "events: " << endl;
//  for (const auto& t : events) {
//    cerr << t.first << ':' << t.second << endl;
//  }
//
//  int last_x = -inf;
//  int current_dfx = 0;
//  long long d = 0;
//  int events_ptr = 0;
//  for (const auto& t : events) {
//    if (t.first >= 0) break;
//    if (last_x != -inf) {
//      current_dfx += 1LL * (t.first - last_x) * d;
//    }
//
//    d += t.second;
//    last_x = t.first;
//    events_ptr++;
//  }
//
//  for (int i = 0; i <= 50; i++) {
//    if (i == events[events_ptr].first) d += events[events_ptr++].second;
//
//    current_dfx += d;
//    debug(i, d, current_dfx);
//  }

  #endif // _debug

}
