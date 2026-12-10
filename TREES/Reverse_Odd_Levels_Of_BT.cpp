#include <bits/stdc++.h>
using namespace std;

/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */

class Solution {
public:
  TreeNode *reverseOddLevels(TreeNode *root) {
    if (!root)
      return NULL;

    queue<TreeNode *> q;
    q.push(root);

    int level = 0;

    while (!q.empty()) {
      int sz = q.size();
      vector<TreeNode *> cur; // Nodes at current level

      while (sz--) {
        TreeNode *u = q.front();
        q.pop();

        cur.push_back(u);

        if (u->left)
          q.push(u->left);

        if (u->right)
          q.push(u->right);
      }

      if (level & 1) {
        int l = 0, r = cur.size() - 1;

        while (l < r) {
          int temp = cur[l]->val;
          cur[l]->val = cur[r]->val;
          cur[r]->val = temp;
          l++;
          r--;
        }
      }

      level++;
    }

    return root;
  }
};