#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vvi = vector<vector<int>>;
using vll = vector<ll>;
using vvll = vector<vector<ll>>;
using vs = vector<string>;
using vb = vector<bool>;
using vvb = vector<vector<bool>>;
using vpii = vector<pii>;
using vvpii = vector<vector<pii>>;
using vpll = vector<pll>;
using vvpll = vector<vector<pll>>;
using T = tuple<ll, ll, ll>;

const int INF = 1e9;
const ll LINF = 4e18;
const int MOD = 1e9 + 7;

static const auto fastio = []() {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  return 0;
}();

#define rv(a)         \
  for (auto &x : (a)) \
  cin >> x
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define pb push_back
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================

Good binary serach problem

==========================
*/

void solve() {
  int n;
  ll k;
  cin >> n >> k;

  vll a(n);
  rv(a);

  sort(all(a));

  vll pref(n + 1, 0);

  for (int i = 0; i < n; i++)
    pref[i + 1] = pref[i] + a[i];

  // Binary search on ans
  auto check = [&](ll d) -> bool {
    for (int i = 0; i < n; i++) {

      // Case 1 : L belongs to original arr
      ll L = a[i];
      ll R = a[i] + d;

      ll leftCnt = i;
      ll leftCost = L * leftCnt - pref[i];

      int j = upper_bound(all(a), R) - a.begin();

      ll rightCnt = n - j;
      ll rightCost = (pref[n] - pref[j]) - R * rightCnt;

      if (leftCost + rightCost <= k)
        return true;

      // Case 2 : R belongs to original arr
      R = a[i];
      L = a[i] - d;

      j = lower_bound(all(a), L) - a.begin();
      leftCost = j * L - pref[j];

      int idx = upper_bound(all(a), R) - a.begin();
      rightCost = (pref[n] - pref[idx]) - R * (n - idx);

      if (leftCost + rightCost <= k)
        return true;
    }

    return false;
  };

  ll low = 0, high = a[n - 1] - a[0];
  ll ans = high;

  while (low <= high) {
    ll mid = low + (high - low) / 2;

    if (check(mid)) {
      ans = mid;
      high = mid - 1;
    } else {
      low = mid + 1;
    }
  }

  cout << ans << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}