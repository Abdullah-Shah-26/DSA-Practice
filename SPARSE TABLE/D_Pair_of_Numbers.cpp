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

#define rv(a) \
  for (auto& x : (a)) cin >> x
#define all(x) begin(x), end(x)
#define rall(x) rbegin(x), rend(x)
#define pb push_back
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define endl '\n'

/*
==========================



==========================
*/

class SparseTable {
 public:
  int n, LOG;
  vvi mn, gc;

  SparseTable(vi& a) {
    n = a.size();
    LOG = 25;

    mn.assign(n, vi(LOG));
    gc.assign(n, vi(LOG));

    for (int i = 0; i < n; i++) {
      mn[i][0] = a[i];
      gc[i][0] = a[i];
    }

    for (int j = 1; j < LOG; j++) {
      for (int i = 0; i + (1 << j) <= n; i++) {
        mn[i][j] = min(mn[i][j - 1], mn[i + (1 << (j - 1))][j - 1]);
        gc[i][j] = gcd(gc[i][j - 1], gc[i + (1 << (j - 1))][j - 1]);
      }
    }
  }

  int getMin(int l, int r) {
    int k = 31 - __builtin_clz(r - l + 1);

    return min(mn[l][k], mn[r - (1 << k) + 1][k]);
  }

  int getGcd(int l, int r) {
    int k = 31 - __builtin_clz(r - l + 1);

    return gcd(gc[l][k], gc[r - (1 << k) + 1][k]);
  }
};

void solve() {
  int n;
  cin >> n;

  vi a(n);
  for (int i = 0; i < n; i++) cin >> a[i];

  SparseTable st(a);

  auto can = [&](int mid) -> bool {
    for (int i = 0; i + mid < n; i++) {
      int mn = st.getMin(i, i + mid);
      int g = st.getGcd(i, i + mid);

      if (mn == g) return 1;
    }

    return 0;
  };

  int low = 0, high = n - 1;
  int ans = 0;

  while (low <= high) {
    int mid = (low + high) >> 1;

    if (can(mid)) {
      ans = mid;
      low = mid + 1;
    } else {
      high = mid - 1;
    }
  }

  vi res;

  for (int i = 0; i + ans < n; i++) {
    if (st.getMin(i, i + ans) == st.getGcd(i, i + ans)) {
      res.pb(i + 1);
    }
  }

  cout << res.size() << " " << ans << endl;

  for (int x : res) cout << x << " ";

  cout << endl;
}

int main() {
  int t = 1;

  while (t--) {
    solve();
  }

  return 0;
}