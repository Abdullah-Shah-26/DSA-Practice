#include <bits/stdc++.h>
using namespace std;

// Lazy SegTree + Monotonic Stack

struct SegTree {
  int n;
  vector<double> sumMx, sumInv, sumProd;
  vector<int> lzMx, lzMn;

  SegTree(int n)
      : n(n), sumMx(4 * n), sumInv(4 * n), sumProd(4 * n), lzMx(4 * n),
        lzMn(4 * n) {}

  void apply(int node, int len, int v, bool ismx) {
    if (ismx) {
      sumMx[node] = (double)v * len;
      sumProd[node] = v * sumInv[node];
      lzMx[node] = v;
    } else {
      sumInv[node] = (double)len / v;
      sumProd[node] = sumMx[node] / v;
      lzMn[node] = v;
    }
  }

  void push(int node, int l, int r) {
    int mid = (l + r) >> 1;
    if (lzMx[node]) {
      apply(2 * node, mid - l + 1, lzMx[node], 1);
      apply(2 * node + 1, r - mid, lzMx[node], 1);
      lzMx[node] = 0;
    }

    if (lzMn[node]) {
      apply(2 * node, mid - l + 1, lzMn[node], 0);
      apply(2 * node + 1, r - mid, lzMn[node], 0);
      lzMn[node] = 0;
    }
  }

  void update(int node, int l, int r, int ql, int qr, int v, bool ismx) {

    if (l > qr || r < ql)
      return;

    if (l >= ql && r <= qr) {
      apply(node, r - l + 1, v, ismx);
      return;
    }

    push(node, l, r);

    int mid = (r + l) / 2;

    update(2 * node, l, mid, ql, qr, v, ismx);
    update(2 * node + 1, mid + 1, r, ql, qr, v, ismx);

    sumMx[node] = sumMx[2 * node] + sumMx[2 * node + 1];
    sumInv[node] = sumInv[2 * node] + sumInv[2 * node + 1];
    sumProd[node] = sumProd[2 * node] + sumProd[2 * node + 1];
  }

  double total() { return sumProd[1]; }
};

class Solution {
public:
  double extremumRatioSum(vector<int> &nums) {
    int n = nums.size();

    SegTree st(n);

    vector<int> mx, mn;

    double ans = 0.0;

    for (int j = 0; j < n; j++) {
      while (!mx.empty() && nums[mx.back()] <= nums[j])
        mx.pop_back();
      while (!mn.empty() && nums[mn.back()] >= nums[j])
        mn.pop_back();

      int mxL = mx.empty() ? 0 : mx.back() + 1;
      st.update(1, 0, n - 1, mxL, j, nums[j], true);

      int mnL = mn.empty() ? 0 : mn.back() + 1;
      st.update(1, 0, n - 1, mnL, j, nums[j], false);

      mx.push_back(j);
      mn.push_back(j);
      ans += st.total();
    }

    return ans;
  }
};