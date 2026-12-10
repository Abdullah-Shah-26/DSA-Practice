#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
  TreeNode *lcaDeepestLeaves(TreeNode *root) {
    if (!root)
      return NULL;

    if (!root->left && !root->right)
      return root;

    queue<TreeNode *> q;
    unordered_map<TreeNode *, TreeNode *> parent;

    q.push(root);
    parent[root] = NULL;

    vector<TreeNode *> lastLevel;

    while (!q.empty()) {
      int sz = q.size();
      lastLevel.clear();

      while (sz--) {
        TreeNode *u = q.front();
        q.pop();

        lastLevel.push_back(u);

        if (u->left) {
          parent[u->left] = u;
          q.push(u->left);
        }

        if (u->right) {
          parent[u->right] = u;
          q.push(u->right);
        }
      }
    }

    unordered_set<TreeNode *> deepest(begin(lastLevel), end(lastLevel));

    while (deepest.size() > 1) {
      unordered_set<TreeNode *> nxt;

      for (auto u : deepest)
        nxt.insert(parent[u]);

      deepest = nxt;
    }

    return *deepest.begin();
  }
};