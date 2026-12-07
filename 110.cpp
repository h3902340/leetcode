using namespace std;


class Solution {
   public:
    bool isBalanced(TreeNode* root) {
        if (root == nullptr) {
            return true;
        }
        if (!isBalanced(root->left)) {
            return false;
        }
        if (!isBalanced(root->right)) {
            return false;
        }
        int l = root->left == nullptr ? 0 : root->left->val;
        int r = root->right == nullptr ? 0 : root->right->val;
        root->val = 1 + max(l, r);
        return abs(l - r) < 2;
    }
};
