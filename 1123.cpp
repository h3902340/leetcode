#include <utility>
using namespace std;

class Solution
{
public:
    TreeNode *lcaDeepestLeaves(TreeNode *root)
    {
        pair<int, TreeNode *> ans = lcaDeepestLeavesRecursive(root);
        return ans.second;
    }

private:
    pair<int, TreeNode *> lcaDeepestLeavesRecursive(TreeNode *root)
    {
        if (!root)
        {
            return {0, nullptr};
        }
        pair<int, TreeNode *> d1 = lcaDeepestLeavesRecursive(root->left);
        pair<int, TreeNode *> d2 = lcaDeepestLeavesRecursive(root->right);
        if (d1.first == d2.first)
        {
            return {d1.first + 1, root};
        }
        else if (d1 > d2)
        {
            return {d1.first + 1, d1.second};
        }
        else
        {
            return {d2.first + 1, d2.second};
        }
    }
};
