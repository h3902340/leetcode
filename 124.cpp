using namespace std;


class Solution {
   public:
    int maxPathSum(TreeNode* root) {
        int res = root->val;
        f(root, res);
        return res;
    }
    int f(TreeNode* root, int& c) {
        int res = 0;
        if (root) {
            int a = max(0, f(root->left, c));
            int b = max(0, f(root->right, c));
            c = max(c, root->val + a + b);
            res = root->val + max(a, b);
        }
        return res;
    }
};
