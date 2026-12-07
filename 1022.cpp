using namespace std;


class Solution {
   public:
    int sumRootToLeaf(TreeNode* root) { return f(root, 0); }
    int f(TreeNode* root, int v) {
        v = (v << 1) | root->val;
        if (root->left == nullptr && root->right == nullptr) {
            return v;
        }
        int s = 0;
        if (root->left) {
            s += f(root->left, v);
        }
        if (root->right) {
            s += f(root->right, v);
        }
        return s;
    }
};
